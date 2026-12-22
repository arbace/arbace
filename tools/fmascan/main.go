// Command fmascan lists the fused multiply-add instructions of a Go executable, each with its package, function and
// source line, and fails on one in Arbace's own Go that is not an explicit FMA call (queue 675, slice 7; 674's fmascan2
// made a tool). Go's specification lets gc fuse x*y + z, and it does on arm64 (FMADD, FMSUB, FNMADD, FNMSUB) and on
// amd64 at GOAMD64=v3 (VFMADD..., VFNMADD..., VFMSUB..., VFNMSUB...); the crops' floating point must be the same on
// every host (674-Q1..Q4), so their Go converts every product (tools/fmacheck), and this scan checks what gc made of it.
//
//	fmascan [-src DIR] [-own REGEXP] [-known FILE] [-go GO] [-q] EXE
//
// EXE is an ELF or Mach-O executable for arm64 or amd64, built by gc with its line table (stage 0, a crop's AOT build,
// any Go program). Each fused instruction's position is the line table's, the innermost inlined call's: FILE:LINE as
// gc recorded it (the printed Go's line directives name the .ae forms, the lines the Go's own).
//
// A site (FILE:LINE) is own when FILE matches -own (default `^arbace/`: every package Arbace prints, crops and their
// shared runtime alike; Go's standard library, runtime, math and compress/flate among them, is reported, not judged).
// An own site is:
//
//	explicit  its line, read in -src's DIR/FILE (bin/fmascan: the checkout's go/; or DIR a printed module's root, FILE
//	          without its module path), calls math/FMA (.ae) or math.FMA( (.go):
//	          the language asks for fma there (Math.fma, C's fma, OCaml's Float.fma, CPython's fma())
//	known     listed in -known FILE (a Clojure-readable file whose "FILE:LINE" strings are the sites), today's sites
//	          of an executable built before the fix; a known site the scan no longer finds is stale, and fails
//	FAIL      anything else, a source line missing included
//
// On arm64 every 32-bit word of the text whose bits are the FP data-processing 3-source group is a fused instruction
// (the decoding is exact; a literal-pool word with those bits would be counted too, none seen). On amd64 a VEX or EVEX
// FMA opcode's bytes are only a candidate, the encoding being variable length: each is confirmed by the pinned
// toolchain's objdump of its function (-go, default $GOROOT/bin/go), which decodes from the function's start.
//
// Output, tab separated, own sites first, sorted by package, function and line:
//
//	VERDICT COUNT INSTRUCTIONS PACKAGE FUNCTION FILE:LINE     a site (VERDICT explicit, known, FAIL or go)
//	package PACKAGE N explicit=E known=K fail=F              each package's totals
//	fmascan: ok|FAIL ...                                     the summary
//
// -q prints only the own sites and the summary. Exit status 0 when no own site fails, 1 when one does, 2 on an error.
package main

import (
	"bufio"
	"bytes"
	"debug/elf"
	"debug/gosym"
	"debug/macho"
	"encoding/binary"
	"flag"
	"fmt"
	"io"
	"os"
	"os/exec"
	"path/filepath"
	"regexp"
	"sort"
	"strconv"
	"strings"
)

type exe struct {
	arch     string // "arm64" or "amd64"
	format   string // "elf" or "macho"
	textAddr uint64
	text     io.ReaderAt
	textSize uint64
	pcln     []byte
}

func open(path string) (*exe, error) {
	if f, err := elf.Open(path); err == nil {
		e := &exe{format: "elf"}
		switch f.Machine {
		case elf.EM_AARCH64:
			e.arch = "arm64"
		case elf.EM_X86_64:
			e.arch = "amd64"
		default:
			return nil, fmt.Errorf("%s: ELF machine %v, neither arm64 nor amd64", path, f.Machine)
		}
		t, p := f.Section(".text"), f.Section(".gopclntab")
		if t == nil || p == nil {
			return nil, fmt.Errorf("%s: no .text or .gopclntab: not a Go executable", path)
		}
		e.textAddr, e.text, e.textSize = t.Addr, t, t.Size
		if e.pcln, err = p.Data(); err != nil {
			return nil, err
		}
		return e, nil
	}
	f, err := macho.Open(path)
	if err != nil {
		return nil, fmt.Errorf("%s: neither ELF nor Mach-O", path)
	}
	e := &exe{format: "macho"}
	switch f.Cpu {
	case macho.CpuArm64:
		e.arch = "arm64"
	case macho.CpuAmd64:
		e.arch = "amd64"
	default:
		return nil, fmt.Errorf("%s: Mach-O CPU %v, neither arm64 nor amd64", path, f.Cpu)
	}
	t, p := f.Section("__text"), f.Section("__gopclntab")
	if t == nil || p == nil {
		return nil, fmt.Errorf("%s: no __text or __gopclntab: not a Go executable", path)
	}
	e.textAddr, e.text, e.textSize = t.Addr, t, t.Size
	if e.pcln, err = p.Data(); err != nil {
		return nil, err
	}
	return e, nil
}

type insn struct {
	pc uint64
	op string
}

var arm64Ops = [4]string{"FMADD", "FMSUB", "FNMADD", "FNMSUB"}
var arm64Types = map[uint32]string{0: "S", 1: "D", 3: "H"}

// scanArm64: the FP data-processing 3-source words (bits 31-24 0x1f: M=0, S=0), FMADD/FMSUB/FNMADD/FNMSUB by o1 (bit
// 21) and o0 (bit 15), single, double or half by ftype (bits 23-22)
func scanArm64(e *exe) ([]insn, error) {
	var out []insn
	r := bufio.NewReaderSize(io.NewSectionReader(e.text, 0, int64(e.textSize)), 1<<20)
	var w [4]byte
	for off := uint64(0); off+4 <= e.textSize; off += 4 {
		if _, err := io.ReadFull(r, w[:]); err != nil {
			return nil, err
		}
		x := binary.LittleEndian.Uint32(w[:])
		if x&0xff000000 != 0x1f000000 {
			continue
		}
		ty, ok := arm64Types[x>>22&3]
		if !ok {
			continue
		}
		out = append(out, insn{e.textAddr + off, arm64Ops[(x>>21&1)<<1|(x>>15&1)] + ty})
	}
	return out, nil
}

// fmaOpcode: the FMA family's opcodes in the 0F38 map (VFMADDSUB, VFMSUBADD, VFMADD, VFMSUB, VFNMADD, VFNMSUB; 132,
// 213 and 231 forms, packed and scalar)
func fmaOpcode(b byte) bool {
	return b >= 0x96 && b <= 0x9f || b >= 0xa6 && b <= 0xaf || b >= 0xb6 && b <= 0xbf
}

// candidatesAmd64: offsets where a VEX3 (C4, map 0F38, pp 66) or EVEX (62, map 0F38, pp 66) prefix precedes an FMA opcode
func candidatesAmd64(e *exe) ([]uint64, error) {
	var out []uint64
	const chunk = 1 << 20
	buf := make([]byte, chunk+8)
	for base := uint64(0); base < e.textSize; base += chunk {
		n := uint64(len(buf))
		if base+n > e.textSize {
			n = e.textSize - base
		}
		m, err := e.text.ReadAt(buf[:n], int64(base))
		if err != nil && err != io.EOF {
			return nil, err
		}
		b := buf[:m]
		for i := 0; i < len(b) && uint64(i) < chunk; i++ {
			switch {
			case b[i] == 0xc4 && i+3 < len(b) && b[i+1]&0x1f == 0x02 && b[i+2]&0x03 == 0x01 && fmaOpcode(b[i+3]):
				out = append(out, base+uint64(i))
			case b[i] == 0x62 && i+4 < len(b) && b[i+1]&0x0f == 0x02 && b[i+2]&0x07 == 0x05 && fmaOpcode(b[i+4]):
				out = append(out, base+uint64(i))
			}
		}
	}
	return out, nil
}

var objdumpLine = regexp.MustCompile(`^\s+\S+:\d+\s+0x([0-9a-f]+)\s+[0-9a-f]+\s+(\S+)`)
var fmaMnemonic = regexp.MustCompile(`^V?FN?M(ADD|SUB)|^VFM(ADDSUB|SUBADD)`)

// confirmAmd64: the candidates that the toolchain's objdump, decoding each candidate's function from its start, shows
// as an FMA instruction at that address
func confirmAmd64(e *exe, path, goCmd string, tab *gosym.Table, cands []uint64) ([]insn, error) {
	if len(cands) == 0 {
		return nil, nil
	}
	funcs := map[string]bool{}
	for _, off := range cands {
		if fn := tab.PCToFunc(e.textAddr + off); fn != nil {
			funcs[fn.Name] = true
		}
	}
	var names []string
	for n := range funcs {
		names = append(names, regexp.QuoteMeta(n))
	}
	sort.Strings(names)
	var out []insn
	// a few functions a run: objdump's regexp is matched against every symbol
	for len(names) > 0 {
		k := min(len(names), 200)
		re := "^(" + strings.Join(names[:k], "|") + ")$"
		names = names[k:]
		cmd := exec.Command(goCmd, "tool", "objdump", "-s", re, path)
		cmd.Stderr = os.Stderr
		o, err := cmd.Output()
		if err != nil {
			return nil, fmt.Errorf("%s tool objdump: %v", goCmd, err)
		}
		sc := bufio.NewScanner(bytes.NewReader(o))
		sc.Buffer(make([]byte, 1<<20), 1<<24)
		for sc.Scan() {
			m := objdumpLine.FindStringSubmatch(sc.Text())
			if m == nil || !fmaMnemonic.MatchString(m[2]) {
				continue
			}
			pc, _ := strconv.ParseUint(m[1], 16, 64)
			out = append(out, insn{pc, m[2]})
		}
	}
	sort.Slice(out, func(i, j int) bool { return out[i].pc < out[j].pc })
	return out, nil
}

// pkgOf: a function's package, its name up to the first dot after the last slash ("arbace/py.(*T).M" is arbace/py's)
func pkgOf(name string) string {
	end := len(name)
	if i := strings.IndexAny(name, "[("); i >= 0 {
		end = i
	}
	i := strings.LastIndex(name[:end], "/")
	if j := strings.Index(name[i+1:end], "."); j >= 0 {
		return name[:i+1+j]
	}
	return name
}

type site struct {
	verdict, pkg, fn, file string
	line                   int
	ops                    map[string]int
	n                      int
}

var knownSite = regexp.MustCompile(`"([^"\s]+:[0-9]+)"`)

func readKnown(path string) (map[string]bool, error) {
	b, err := os.ReadFile(path)
	if err != nil {
		return nil, err
	}
	k := map[string]bool{}
	for _, l := range strings.Split(string(b), "\n") {
		if i := strings.Index(l, ";"); i >= 0 { // a comment (no site string holds a semicolon)
			l = l[:i]
		}
		for _, m := range knownSite.FindAllStringSubmatch(l, -1) {
			k[m[1]] = true
		}
	}
	return k, nil
}

type lines struct {
	dirs  []string
	files map[string][]string
}

// get: FILE's line N, FILE read in the first of the source directories that has it, as DIR/FILE (DIR a tree whose
// arbace/ is go/arbace, the checkout's go/) or as DIR/FILE without its first element (DIR a printed module's root, its
// module path that element, the crops' AOT builds' print/mod)
func (s *lines) get(file string, n int) (string, bool) {
	ls, ok := s.files[file]
	if !ok {
		rest := file
		if i := strings.Index(file, "/"); i >= 0 {
			rest = file[i+1:]
		}
	find:
		for _, d := range s.dirs {
			for _, f := range []string{file, rest} {
				if b, err := os.ReadFile(filepath.Join(d, filepath.FromSlash(f))); err == nil {
					ls = strings.Split(string(b), "\n")
					break find
				}
			}
		}
		s.files[file] = ls
	}
	if n < 1 || n > len(ls) {
		return "", false
	}
	return ls[n-1], true
}

func explicitCall(file, text string) bool {
	if strings.HasSuffix(file, ".ae") {
		return strings.Contains(text, "math/FMA")
	}
	return strings.Contains(text, "math.FMA(")
}

func main() {
	src := flag.String("src", "", "the source trees the executable's own FILEs are read from, a list of DIRs (bin/fmascan: the checkout's go/)")
	ownRe := flag.String("own", `^arbace/`, "the own sites' FILE regexp")
	knownPath := flag.String("known", "", "a file of known sites, \"FILE:LINE\" strings")
	goCmd := flag.String("go", "", "the go command whose objdump confirms amd64's candidates (default $GOROOT/bin/go)")
	quiet := flag.Bool("q", false, "print only the own sites and the summary")
	flag.Usage = func() {
		fmt.Fprintln(os.Stderr, "usage: fmascan [-src DIR] [-own REGEXP] [-known FILE] [-go GO] [-q] EXE")
		flag.PrintDefaults()
	}
	flag.Parse()
	if flag.NArg() != 1 {
		flag.Usage()
		os.Exit(2)
	}
	die := func(err error) {
		fmt.Fprintln(os.Stderr, "fmascan:", err)
		os.Exit(2)
	}
	path := flag.Arg(0)
	own, err := regexp.Compile(*ownRe)
	if err != nil {
		die(err)
	}
	if *src == "" {
		die(fmt.Errorf("-src: the source tree is required (bin/fmascan passes the checkout's go/)"))
	}
	var known map[string]bool
	if *knownPath != "" {
		if known, err = readKnown(*knownPath); err != nil {
			die(err)
		}
	}
	e, err := open(path)
	if err != nil {
		die(err)
	}
	tab, err := gosym.NewTable(nil, gosym.NewLineTable(e.pcln, e.textAddr))
	if err != nil {
		die(fmt.Errorf("%s: its line table: %v", path, err))
	}
	var found []insn
	switch e.arch {
	case "arm64":
		found, err = scanArm64(e)
	case "amd64":
		var cands []uint64
		if cands, err = candidatesAmd64(e); err == nil {
			g := *goCmd
			if g == "" {
				g = filepath.Join(os.Getenv("GOROOT"), "bin", "go")
			}
			found, err = confirmAmd64(e, path, g, tab, cands)
		}
	}
	if err != nil {
		die(err)
	}
	src2 := &lines{dirs: filepath.SplitList(*src), files: map[string][]string{}}
	sites := map[string]*site{}
	for _, in := range found {
		file, line, fn := tab.PCToLine(in.pc)
		name := "?"
		if fn != nil {
			name = fn.Name
		}
		key := name + "\x00" + file + ":" + strconv.Itoa(line)
		s := sites[key]
		if s == nil {
			s = &site{pkg: pkgOf(name), fn: name, file: file, line: line, ops: map[string]int{}}
			loc := file + ":" + strconv.Itoa(line)
			switch {
			case !own.MatchString(file):
				s.verdict = "go"
			case known[loc]:
				s.verdict = "known"
			default:
				if text, ok := src2.get(file, line); ok && explicitCall(file, text) {
					s.verdict = "explicit"
				} else {
					s.verdict = "FAIL"
				}
			}
			sites[key] = s
		}
		s.ops[in.op]++
		s.n++
	}
	var list []*site
	for _, s := range sites {
		list = append(list, s)
	}
	rank := func(s *site) int {
		if s.verdict == "go" {
			return 1
		}
		return 0
	}
	sort.Slice(list, func(i, j int) bool {
		a, b := list[i], list[j]
		if rank(a) != rank(b) {
			return rank(a) < rank(b)
		}
		if a.pkg != b.pkg {
			return a.pkg < b.pkg
		}
		if a.fn != b.fn {
			return a.fn < b.fn
		}
		if a.file != b.file {
			return a.file < b.file
		}
		return a.line < b.line
	})
	type tot struct{ n, explicit, known, fail int }
	tots := map[string]*tot{}
	var pkgs []string
	var total, ownN, explicitN, knownN, failN int
	seenKnown := map[string]bool{}
	w := bufio.NewWriter(os.Stdout)
	for _, s := range list {
		var ops []string
		for op := range s.ops {
			ops = append(ops, op)
		}
		sort.Strings(ops)
		for i, op := range ops {
			ops[i] = fmt.Sprintf("%s×%d", op, s.ops[op])
		}
		if !*quiet || s.verdict != "go" {
			fmt.Fprintf(w, "%s\t%d\t%s\t%s\t%s\t%s:%d\n", s.verdict, s.n, strings.Join(ops, ","), s.pkg, s.fn, s.file, s.line)
		}
		t := tots[s.pkg]
		if t == nil {
			t = &tot{}
			tots[s.pkg] = t
			pkgs = append(pkgs, s.pkg)
		}
		t.n += s.n
		total += s.n
		switch s.verdict {
		case "explicit":
			t.explicit += s.n
		case "known":
			t.known += s.n
			seenKnown[s.file+":"+strconv.Itoa(s.line)] = true
		case "FAIL":
			t.fail += s.n
		}
		if s.verdict != "go" {
			ownN += s.n
		}
	}
	for _, p := range pkgs {
		t := tots[p]
		explicitN += t.explicit
		knownN += t.known
		failN += t.fail
		fmt.Fprintf(w, "package\t%s\t%d\texplicit=%d\tknown=%d\tfail=%d\n", p, t.n, t.explicit, t.known, t.fail)
	}
	var stale []string
	for k := range known {
		if !seenKnown[k] {
			stale = append(stale, k)
		}
	}
	sort.Strings(stale)
	for _, k := range stale {
		fmt.Fprintf(w, "stale\t%s\tknown, no longer fused: remove it from %s\n", k, *knownPath)
	}
	verdict := "ok"
	if failN > 0 || len(stale) > 0 {
		verdict = "FAIL"
	}
	fmt.Fprintf(w, "fmascan: %s, %s (%s, %s): %d fused instructions, %d in own sites (explicit %d, known %d, failing %d), %d stale known sites\n",
		verdict, path, e.arch, e.format, total, ownN, explicitN, knownN, failN, len(stale))
	w.Flush()
	if verdict != "ok" {
		os.Exit(1)
	}
}
