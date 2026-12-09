// Command rsqrtrec records the CPU's VRSQRTPS as an oracle record (queue 633, 633-D22 (a), the user's ruling: rsqrt.mlir#1's
// x86.avx.rsqrt, llvm.x86.avx.rsqrt.ps.256, whose result is the CPU's approximation, recorded on the main host and ported into
// x86i and mliri; doc/mlir/MLIRI.md §17). Plain Go and Go assembly (kernel_amd64.s), built by TamaGo's go alone, no cgo:
//
//	cd test/mlir/rsqrt/recorder
//	GOROOT=$ARBACE_GOROOT GOTOOLCHAIN=local GOFLAGS= GOWORK=off GO111MODULE=on GOPROXY=off CGO_ENABLED=0 GOOS=linux GOARCH=amd64 \
//	  $ARBACE_GOROOT/bin/go build -trimpath -buildvcs=false -o rsqrtrec .
//	./rsqrtrec -out .. -name vrsqrtps-zen3 [-workers 8]
//
// Exit 0: the model equals the CPU over every input; 3: the record is written but the model differs or the special rows
// contradict the rules (the header lists both); 1: no record (no AVX, an I/O error). Light: about 0.4 GiB, the sweep's
// goroutines (-workers, at most 8 by default) on as many cores; xz on one.
//
// What it does, in order:
//  1. The CPU: /proc/cpuinfo's first processor (vendor, model name, family, model, stepping, microcode, the flags avx, avx2 and
//     avx512f) into the header; no run without AVX (CPUID.1:ECX's AVX and OSXSAVE, XCR0's YMM state; and cpuinfo's flag).
//  2. The record: VRSQRTPS of every input of both exponent parities, x in [1,2) (exponent field 127) and [2,4) (128), all 2^23
//     mantissas each: 2^24 outputs, MXCSR 0x1f80 (round to nearest, every exception masked, DAZ and FTZ off) for every call.
//  3. The smallest table: per parity the smallest k such that the output is constant over every block of 2^(23-k) mantissas.
//     When none below 23 works (an interpolated approximation), the simplest exact linear model is searched (per block of
//     2^(23-j) mantissas, the output a base minus (a * (t >> r) + c) >> s, t the mantissa's low 23-j bits, c 0 or 2^(s-1)), and
//     the 2^24 outputs are kept as the record (NAME-outputs.bin.xz).
//  4. The special values as rows (zeros, denormals, negatives, infinities, quiet and signalling NaNs with payloads, the normal
//     range's ends), each alone in its vector, MXCSR as found and after the instruction (0x1f80 loaded before it); the denormal
//     rows again under DAZ and FTZ (0x9fc0); the rules the model takes for them derived from the rows (a contradiction listed,
//     not fatal: the sweep counts what the rules miss).
//  5. The model check: every one of the 2^32 inputs run by the CPU and by the model (the table, the exponent rule: the output's
//     exponent field moved by -(e - e0)/2 from the recorded pair's, and the special rules), bit for bit; the verdict, the count
//     by class and the first 16 counterexamples. The positive normals' part is step 2's proof: the output's mantissa a function
//     of (parity, mantissa) and its exponent of the input's exponent, every exponent field 1-254 against the recorded pair
//     (`:exponent-rule`, the differing ones by field).
//
// Written: NAME.edn (the header: the CPU, the kernel, the method, the table or the model, the specials, the verdict and the
// seconds, the sha256 of every file written and of the recorder's sources), and beside it NAME-table.bin.xz when the table is
// over 2^12 entries a parity (k > 12) and NAME-outputs.bin.xz when no k below 23 works (xz -9e -T1, its version in the header).
// A stub kernel (kernel_stub.go: arm64, or -tags rsqrtstub) runs everything but the CPU, for testing; its modes (RSQRT_STUB)
// include the recorder's negative controls (test.sh: each must give its verdict).
package main

import (
	"bufio"
	"bytes"
	"crypto/sha256"
	"embed"
	"encoding/binary"
	"encoding/hex"
	"flag"
	"fmt"
	"io/fs"
	"math"
	"os"
	"os/exec"
	"path/filepath"
	"runtime"
	"sort"
	"strings"
	"sync"
	"sync/atomic"
	"time"
)

//go:embed go.mod *.go *.s
var sources embed.FS

const (
	mxDefault = 0x1f80 // round to nearest, every exception masked, DAZ and FTZ off: MXCSR's power-on state
	mxDAZFTZ  = 0x9fc0 // the same with DAZ (bit 6) and FTZ (bit 15) on: the denormal rows again
)

var (
	outDir   = flag.String("out", ".", "the directory the record is written into")
	name     = flag.String("name", "vrsqrtps-zen3", "the record's name: NAME.edn and its files")
	workers  = flag.Int("workers", min(runtime.NumCPU(), 8), "the sweep's goroutines")
	chunks   = flag.Int("sweep-chunks", 1<<16, "the sweep's chunks of 2^16 inputs (2^16: all 2^32; fewer: a test)")
	noRecord = flag.Bool("dry", false, "check and print, write nothing")
)

func die(format string, a ...any) {
	fmt.Fprintf(os.Stderr, "rsqrtrec: "+format+"\n", a...)
	os.Exit(1)
}

// cpuInfo is /proc/cpuinfo's first processor's fields the header names.
func cpuInfo() (map[string]string, error) {
	f, err := os.Open("/proc/cpuinfo")
	if err != nil {
		return nil, err
	}
	defer f.Close()
	m := map[string]string{}
	sc := bufio.NewScanner(f)
	sc.Buffer(make([]byte, 1<<20), 1<<20)
	for sc.Scan() {
		l := sc.Text()
		if l == "" && len(m) > 0 {
			break
		}
		k, v, ok := strings.Cut(l, ":")
		if !ok {
			continue
		}
		m[strings.TrimSpace(k)] = strings.TrimSpace(v)
	}
	return m, sc.Err()
}

func hasFlag(flags, f string) bool {
	for _, x := range strings.Fields(flags) {
		if x == f {
			return true
		}
	}
	return false
}

// run8 is the unit on one vector under MXCSR mx: x in lane 0, 1.0 in the others; its output, MXCSR as found before the call
// and MXCSR after the instruction (mx loaded before it: the flags it raised).
func run8(x, mx uint32) (uint32, uint32, uint32) {
	src := []uint32{x, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000, 0x3f800000}
	dst := make([]uint32, 8)
	b, a := rsqrtBatch(dst, src, mx)
	return dst[0], b, a
}

// The record: rec[par][m], the output for (127 + par) << 23 | m.
var rec [2][]uint32

func record() {
	for par := 0; par < 2; par++ {
		src := make([]uint32, 1<<23)
		for m := range src {
			src[m] = uint32(127+par)<<23 | uint32(m)
		}
		rec[par] = make([]uint32, 1<<23)
		rsqrtBatch(rec[par], src, mxDefault)
	}
}

// smallestK is the smallest k whose blocks of 2^(23-k) mantissas each hold one output.
func smallestK(v []uint32) int {
	for k := 0; k <= 23; k++ {
		b := 1 << (23 - k)
		ok := true
		for i := 0; i < len(v) && ok; i += b {
			x := v[i]
			for _, y := range v[i : i+b] {
				if y != x {
					ok = false
					break
				}
			}
		}
		if ok {
			return k
		}
	}
	return 23
}

// linModel is a model of an interpolating unit: per block of 2^(23-J) mantissas (both parities, J bits of the index),
// out = Base - ((A * (t >> R) + C) >> S), t = m's low 23-J bits; Base and A per block.
type linModel struct {
	J, R, S int
	C       uint64
	Base, A [2][]uint32
}

// fitBlock finds the smallest A for one block (false when none fits): v the block's outputs, each t's constraint
// (A * (t >> r) + c) >> s == base - v[t] an interval of A, intersected.
func fitBlock(v []uint32, r, s int, c uint64) (uint32, bool) {
	base := int64(v[0])
	lo, hi := int64(0), int64(math.MaxUint32)
	for t, y := range v {
		d := base - int64(y)
		tt := int64(t >> r)
		if tt == 0 {
			if d != int64(c>>s) {
				return 0, false
			}
			continue
		}
		l := (d<<s - int64(c) + tt - 1) / tt
		h := ((d+1)<<s - 1 - int64(c)) / tt
		if d<<s-int64(c) < 0 {
			l = 0
		}
		if l > lo {
			lo = l
		}
		if h < hi {
			hi = h
		}
		if lo > hi || d < 0 {
			return 0, false
		}
	}
	return uint32(lo), true
}

// fitLinear is the simplest linear model (the smallest J, then R, then S, then C) that gives every recorded output, or nil.
func fitLinear(maxJ int, limit time.Duration) *linModel {
	t0 := time.Now()
	for j := 1; j <= maxJ; j++ {
		if time.Since(t0) > limit {
			fmt.Printf("rsqrtrec: the linear model's search stopped after %s at J %d\n", limit, j)
			return nil
		}
		b := 1 << (23 - j)
		for r := 0; r < 23-j; r++ {
			for s := 0; s <= 24; s++ {
				for _, c := range []uint64{0, 1 << s >> 1} {
					if s == 0 && c != 0 {
						continue
					}
					m := &linModel{J: j, R: r, S: s, C: c}
					ok := true
					for par := 0; par < 2 && ok; par++ {
						for i := 0; i < 1<<23 && ok; i += b {
							a, fit := fitBlock(rec[par][i:i+b], r, s, c)
							if !fit {
								ok = false
								break
							}
							m.Base[par] = append(m.Base[par], rec[par][i])
							m.A[par] = append(m.A[par], a)
						}
					}
					if ok {
						return m
					}
				}
			}
		}
	}
	return nil
}

// The special rules, derived from the rows.
type rules struct {
	PosZero, NegZero uint32 // the outputs of +0 and -0
	PosInf, NegInf   uint32
	Negative         uint32 // every negative normal's output (one value)
	NaN              string // "quiet": x | 0x400000, sign and payload kept
	PosDen, NegDen   string // "as-zero" (the zero's output), "normalized" (the normal rule after normalizing), "negative" (NegDen: Negative)
}

func lookup(par int, m uint32) uint32 { return rec[par][m] }

// normal is the model's output for a positive input of exponent field e (which may be below 1: a normalized denormal) and
// mantissa m: the recorded pair's output, its exponent field moved by -(e - e0)/2.
func normal(e int, m uint32) uint32 {
	par := (e - 127) & 1
	return uint32(int64(lookup(par, m)) - int64((e-127-par)/2)<<23)
}

func model(rl *rules, x uint32) uint32 {
	sign, e, m := x>>31, int(x>>23&0xff), x&0x7fffff
	switch {
	case e == 0xff && m != 0:
		return x | 0x400000
	case e == 0xff && sign == 0:
		return rl.PosInf
	case e == 0xff:
		return rl.NegInf
	case e == 0 && m == 0 && sign == 0:
		return rl.PosZero
	case e == 0 && m == 0:
		return rl.NegZero
	case e == 0 && sign == 0:
		if rl.PosDen == "as-zero" {
			return rl.PosZero
		}
		s := 0
		for m&0x800000 == 0 {
			m <<= 1
			s++
		}
		return normal(1-s, m&0x7fffff)
	case e == 0:
		if rl.NegDen == "as-zero" {
			return rl.NegZero
		}
		return rl.Negative
	case sign == 1:
		return rl.Negative
	}
	return normal(e, m)
}

// class is an input's class for the sweep's counts, an index of classes.
func class(x uint32) int {
	sign, e, m := x>>31, x>>23&0xff, x&0x7fffff
	switch {
	case e == 0xff && m != 0:
		return 6
	case e == 0xff:
		return 5
	case e == 0 && m == 0:
		return 4
	case e == 0 && sign == 0:
		return 2
	case e == 0:
		return 3
	case sign == 1:
		return 1
	}
	return 0
}

var classes = []string{"normal+", "normal-", "denormal+", "denormal-", "zero", "inf", "nan"}

type mismatch struct{ In, CPU, Model uint32 }

// sweep runs every input of the chunks [0, n) (2^16 inputs each) through the CPU and the model.
// expBad counts each exponent field's positive normals the model gives otherwise (the exponent rule's proof).
func sweep(rl *rules, n int) ([7][2]uint64, [256]uint64, []mismatch) {
	var next atomic.Int64
	var mu sync.Mutex
	var counts [7][2]uint64
	var expBad [256]uint64
	var first []mismatch
	var wg sync.WaitGroup
	for w := 0; w < *workers; w++ {
		wg.Add(1)
		go func() {
			defer wg.Done()
			runtime.LockOSThread()
			src := make([]uint32, 1<<16)
			dst := make([]uint32, 1<<16)
			var local [7][2]uint64
			var localExp [256]uint64
			var mine []mismatch
			for {
				c := int(next.Add(1) - 1)
				if c >= n {
					break
				}
				for i := range src {
					src[i] = uint32(c)<<16 | uint32(i)
				}
				rsqrtBatch(dst, src, mxDefault)
				for i, x := range src {
					k := class(x)
					local[k][0]++
					if y := model(rl, x); y != dst[i] {
						local[k][1]++
						if k == 0 {
							localExp[x>>23]++
						}
						if len(mine) < 16 {
							mine = append(mine, mismatch{x, dst[i], y})
						}
					}
				}
			}
			mu.Lock()
			for k := range local {
				counts[k][0] += local[k][0]
				counts[k][1] += local[k][1]
			}
			for e := range localExp {
				expBad[e] += localExp[e]
			}
			first = append(first, mine...)
			mu.Unlock()
		}()
	}
	wg.Wait()
	sort.Slice(first, func(i, j int) bool { return first[i].In < first[j].In })
	if len(first) > 16 {
		first = first[:16]
	}
	return counts, expBad, first
}

// The special values' rows.
var specials = []struct {
	X    uint32
	What string
}{
	{0x00000000, "+0"}, {0x80000000, "-0"},
	{0x00000001, "the smallest denormal"}, {0x00000002, "a denormal"}, {0x00000003, "a denormal"}, {0x00000400, "a denormal"},
	{0x00012345, "a denormal"}, {0x00400000, "a denormal"}, {0x00400001, "a denormal"}, {0x007fffff, "the largest denormal"},
	{0x80000001, "the negative smallest denormal"}, {0x80400000, "a negative denormal"}, {0x807fffff, "the negative largest denormal"},
	{0x00800000, "the smallest normal"}, {0x3f800000, "1"}, {0x40800000, "4"}, {0x7f7fffff, "the largest normal"},
	{0x80800000, "the negative smallest normal"}, {0xbf800000, "-1"}, {0xbfc00000, "-1.5"}, {0xc0000000, "-2"},
	{0xff7fffff, "the negative largest normal"},
	{0x7f800000, "+inf"}, {0xff800000, "-inf"},
	{0x7fc00000, "the default quiet NaN, positive"}, {0xffc00000, "the default quiet NaN (the indefinite)"},
	{0x7fc12345, "a quiet NaN with a payload"}, {0xffd55555, "a negative quiet NaN with a payload"}, {0x7fffffff, "a quiet NaN, every payload bit"},
	{0x7f800001, "a signalling NaN, the smallest payload"}, {0x7fa00000, "a signalling NaN"}, {0xff812345, "a negative signalling NaN with a payload"},
	{0x7fbfffff, "a signalling NaN, every payload bit"},
}

type row struct {
	X, Out, Before, After uint32
	What                  string
}

// deriveRules derives the special rules from the rows; what the rows contradict is listed, the rules then the first reading
// (the sweep counts what they miss).
func deriveRules(rows []row) (*rules, []string) {
	var errs []string
	out := map[uint32]uint32{}
	for _, r := range rows {
		out[r.X] = r.Out
	}
	rl := &rules{PosZero: out[0], NegZero: out[0x80000000], PosInf: out[0x7f800000], NegInf: out[0xff800000],
		Negative: out[0xbf800000], NaN: "quiet"}
	for _, r := range rows {
		sign, e, m := r.X>>31, r.X>>23&0xff, r.X&0x7fffff
		switch {
		case e == 0xff && m != 0 && r.Out != r.X|0x400000:
			errs = append(errs, fmt.Sprintf("NaN %08x gives %08x, not itself quieted (payload and sign kept)", r.X, r.Out))
		case e != 0 && e != 0xff && sign == 1 && r.Out != rl.Negative:
			errs = append(errs, fmt.Sprintf("negative normals differ: %08x gives %08x, -1 %08x", r.X, r.Out, rl.Negative))
		}
	}
	den := func(neg bool) string {
		mode := ""
		for _, r := range rows {
			if r.X&0x7f800000 != 0 || r.X&0x7fffff == 0 || (r.X>>31 == 1) != neg {
				continue
			}
			var m string
			switch {
			case neg && r.Out == rl.NegZero:
				m = "as-zero"
			case neg && r.Out == rl.Negative:
				m = "negative"
			case !neg && r.Out == rl.PosZero:
				m = "as-zero"
			case !neg:
				m = "normalized" // held to the model by the rows' check below and by the sweep
			default:
				errs = append(errs, fmt.Sprintf("negative denormal %08x gives %08x: neither -0's nor a negative's output", r.X, r.Out))
				continue
			}
			if mode != "" && m != mode {
				errs = append(errs, fmt.Sprintf("the denormals' rows disagree (%s, %s at %08x)", mode, m, r.X))
				continue
			}
			mode = m
		}
		if mode == "" {
			mode = "as-zero"
		}
		return mode
	}
	rl.PosDen = den(false)
	rl.NegDen = den(true)
	for _, r := range rows {
		if y := model(rl, r.X); y != r.Out {
			errs = append(errs, fmt.Sprintf("the rules give %08x for %08x (%s), the CPU %08x", y, r.X, r.What, r.Out))
		}
	}
	return rl, errs
}

func sha(b []byte) string {
	h := sha256.Sum256(b)
	return hex.EncodeToString(h[:])
}

func xzVersion() string {
	out, err := exec.Command("xz", "--version").Output()
	if err != nil {
		die("xz: %v (the record's files are xz -9e -T1)", err)
	}
	return strings.SplitN(string(out), "\n", 2)[0]
}

// writeXZ writes b compressed by xz -9e -T1 into path; the sha256 of b and of the file.
func writeXZ(path string, b []byte) (string, string) {
	cmd := exec.Command("xz", "-9e", "-T1", "-c")
	cmd.Stdin = bytes.NewReader(b)
	out, err := cmd.Output()
	if err != nil {
		die("xz: %v", err)
	}
	if err := os.WriteFile(path, out, 0o644); err != nil {
		die("%v", err)
	}
	return sha(b), sha(out)
}

func le32(v []uint32) []byte {
	b := make([]byte, 4*len(v))
	for i, x := range v {
		binary.LittleEndian.PutUint32(b[4*i:], x)
	}
	return b
}

func hexWords(v []uint32) string {
	var sb strings.Builder
	for i, x := range v {
		if i > 0 {
			if i%8 == 0 {
				sb.WriteString("\n    ")
			} else {
				sb.WriteByte(' ')
			}
		}
		fmt.Fprintf(&sb, "%08x", x)
	}
	return sb.String()
}

func main() {
	flag.Parse()
	t0 := time.Now()
	info, err := cpuInfo()
	if err != nil {
		die("/proc/cpuinfo: %v", err)
	}
	ok, why := avxUsable()
	if !ok {
		die("no AVX: %s", why)
	}
	if !strings.HasPrefix(kernelName, "stub") && !hasFlag(info["flags"], "avx") {
		die("/proc/cpuinfo's flags hold no avx")
	}
	fmt.Printf("rsqrtrec: %s, %s; kernel %s; %d workers\n", info["model name"], why, kernelName, *workers)

	// 2. the record
	t := time.Now()
	record()
	tRecord := time.Since(t)
	ks := [2]int{smallestK(rec[0]), smallestK(rec[1])}
	k := max(ks[0], ks[1])
	fmt.Printf("rsqrtrec: 2^24 outputs recorded in %.1f s; the smallest k: [1,2) %d, [2,4) %d\n", tRecord.Seconds(), ks[0], ks[1])
	var lm *linModel
	if k > 12 {
		t = time.Now()
		lm = fitLinear(min(k-1, 16), 10*time.Minute)
		switch {
		case lm != nil:
			fmt.Printf("rsqrtrec: k %d; a linear model: J %d, R %d, S %d, C %d (%.1f s)\n", k, lm.J, lm.R, lm.S, lm.C, time.Since(t).Seconds())
		case k >= 23:
			fmt.Printf("rsqrtrec: no table below 23 bits and no linear model with J <= 16 (%.1f s): the 2^24 outputs are the record\n", time.Since(t).Seconds())
		default:
			fmt.Printf("rsqrtrec: k %d, no linear model with J < k (%.1f s)\n", k, time.Since(t).Seconds())
		}
	}

	// 4. the specials
	var rows, dazRows []row
	for _, s := range specials {
		y, b, a := run8(s.X, mxDefault)
		rows = append(rows, row{s.X, y, b, a, s.What})
		if s.X&0x7f800000 == 0 || s.X&0x7fffffff == 0x00800000 {
			y, b, a := run8(s.X, mxDAZFTZ)
			dazRows = append(dazRows, row{s.X, y, b, a, s.What})
		}
	}
	rl, ruleErrs := deriveRules(rows)
	for _, r := range rows {
		if r.After != mxDefault {
			ruleErrs = append(ruleErrs, fmt.Sprintf("%08x (%s) leaves MXCSR %04x, not %04x: a flag raised", r.X, r.What, r.After, mxDefault))
		}
	}
	if len(ruleErrs) > 0 {
		for _, r := range rows {
			fmt.Printf("  %08x -> %08x  MXCSR %#x -> %#x  %s\n", r.X, r.Out, r.Before, r.After, r.What)
		}
		for _, e := range ruleErrs {
			fmt.Printf("rsqrtrec: the special rows: %s\n", e)
		}
	}

	// 5. the model check
	t = time.Now()
	counts, expBad, first := sweep(rl, *chunks)
	tSweep := time.Since(t)
	var total, bad uint64
	for _, v := range counts {
		total += v[0]
		bad += v[1]
	}
	verdict := "equal"
	if bad != 0 {
		verdict = "differ"
	}
	fmt.Printf("rsqrtrec: the model against the CPU over %d inputs: %s (%d differ) in %.1f s\n", total, verdict, bad, tSweep.Seconds())
	for i, c := range classes {
		fmt.Printf("  %-10s %11d inputs, %d differ\n", c, counts[i][0], counts[i][1])
	}
	var expDiffer []string
	for e, n := range expBad {
		if n != 0 {
			expDiffer = append(expDiffer, fmt.Sprintf("%d %d", e, n))
		}
	}
	fmt.Printf("rsqrtrec: the exponent rule over the positive normals' exponent fields 1-254: %d differ\n", counts[0][1])
	for _, m := range first {
		fmt.Printf("  differs: %08x: the CPU %08x, the model %08x\n", m.In, m.CPU, m.Model)
	}
	status := 0
	if bad != 0 || len(ruleErrs) > 0 {
		status = 3
	}
	if *noRecord {
		os.Exit(status)
	}

	// the files
	files := map[string][2]string{} // name: [raw sha256, file sha256]
	var tableEDN string
	switch {
	case k <= 12:
		tableEDN = fmt.Sprintf(" :table {:k %d :entries [%d %d] :hex\n   [\"%s\"\n    \"%s\"]}\n", k, 1<<k, 1<<k,
			hexWords(blocks(rec[0], k)), hexWords(blocks(rec[1], k)))
	case k < 23:
		f := *name + "-table.bin.xz"
		raw := le32(append(blocks(rec[0], k), blocks(rec[1], k)...))
		r, x := writeXZ(filepath.Join(*outDir, f), raw)
		files[f] = [2]string{r, x}
		tableEDN = fmt.Sprintf(" :table {:k %d :entries [%d %d] :file %q :format \"2 x 2^k little-endian uint32, [1,2)'s then [2,4)'s, xz -9e -T1\"}\n", k, 1<<k, 1<<k, f)
	default:
		f := *name + "-outputs.bin.xz"
		var deltas []uint32
		for par := 0; par < 2; par++ {
			prev := uint32(0)
			for _, y := range rec[par] {
				deltas = append(deltas, y-prev)
				prev = y
			}
		}
		r, x := writeXZ(filepath.Join(*outDir, f), le32(deltas))
		files[f] = [2]string{r, x}
		tableEDN = fmt.Sprintf(" :table {:k 23 :outputs %q :format \"2^24 little-endian uint32, [1,2)'s 2^23 then [2,4)'s, each the difference from the previous output of its parity (the first from 0), xz -9e -T1\"}\n", f)
	}
	switch {
	case lm != nil:
		mf := *name + "-model.bin.xz"
		var v []uint32
		for par := 0; par < 2; par++ {
			for i := range lm.Base[par] {
				v = append(v, lm.Base[par][i], lm.A[par][i])
			}
		}
		r, x := writeXZ(filepath.Join(*outDir, mf), le32(v))
		files[mf] = [2]string{r, x}
		tableEDN += fmt.Sprintf(" :model {:kind :linear :j %d :r %d :s %d :c %d :file %q :rule \"out = base - ((a * (t >> r) + c) >> s), t the mantissa's low 23-j bits, (base, a) the block's of the mantissa's top j bits\" :format \"2 x 2^j pairs of little-endian uint32 base, a; [1,2)'s then [2,4)'s, xz -9e -T1\"}\n", lm.J, lm.R, lm.S, lm.C, mf)
	case k > 12:
		tableEDN += " :model nil ;; none found here: a model may be fitted from the record's outputs offline\n"
	}
	var src []string
	fs.WalkDir(sources, ".", func(p string, d fs.DirEntry, err error) error {
		if err == nil && !d.IsDir() {
			b, _ := sources.ReadFile(p)
			src = append(src, fmt.Sprintf("%q %q", p, sha(b)))
		}
		return nil
	})
	sort.Strings(src)
	var sb strings.Builder
	fmt.Fprintf(&sb, ";; VRSQRTPS's record (queue 633, 633-D22 (a); doc/mlir/MLIRI.md §17), written by test/mlir/rsqrt/recorder (rsqrtrec).\n")
	fmt.Fprintf(&sb, ";; Read with the Clojure reader. Inputs and outputs are IEEE single bit patterns in hex.\n{")
	fmt.Fprintf(&sb, ":record %q\n :date %q\n", *name, time.Now().UTC().Format(time.RFC3339))
	fmt.Fprintf(&sb, " :cpu {:vendor %q :model-name %q :family %q :model %q :stepping %q :microcode %q\n       :avx %v :avx2 %v :avx512f %v :check %q}\n",
		info["vendor_id"], info["model name"], info["cpu family"], info["model"], info["stepping"], info["microcode"],
		hasFlag(info["flags"], "avx"), hasFlag(info["flags"], "avx2"), hasFlag(info["flags"], "avx512f"), why)
	fmt.Fprintf(&sb, " :kernel %q\n :go %q\n :xz %q\n", kernelName, runtime.Version()+" "+runtime.GOOS+"/"+runtime.GOARCH, xzVersion())
	fmt.Fprintf(&sb, " :method \"VRSQRTPS ymm over all 2^23 mantissas of x in [1,2) (exponent field 127) and [2,4) (128), MXCSR 0x1f80 loaded for every call; the smallest k per parity whose blocks of 2^(23-k) mantissas hold one output; the specials one a vector (lanes 1-7 1.0), MXCSR as found before the call and after the instruction (0x1f80 loaded before it: the flags it raised), the denormal rows again under DAZ and FTZ (0x9fc0); the model (the table, the exponent rule: the recorded pair's output with its exponent field moved by -(e - 127 - parity)/2, a positive denormal normalized first when the rules say so, the special rules) against the CPU over all 2^32 inputs\"\n")
	fmt.Fprintf(&sb, " :k [%d %d]\n%s", ks[0], ks[1], tableEDN)
	fmt.Fprintf(&sb, " :rules {:pos-zero \"%08x\" :neg-zero \"%08x\" :pos-inf \"%08x\" :neg-inf \"%08x\" :negative \"%08x\" :nan %q :pos-denormal %q :neg-denormal %q}\n",
		rl.PosZero, rl.NegZero, rl.PosInf, rl.NegInf, rl.Negative, rl.NaN, rl.PosDen, rl.NegDen)
	fmt.Fprintf(&sb, " :specials ;; [input output MXCSR-before MXCSR-after what]\n [")
	for i, r := range rows {
		if i > 0 {
			sb.WriteString("\n  ")
		}
		fmt.Fprintf(&sb, "[\"%08x\" \"%08x\" \"%04x\" \"%04x\" %q]", r.X, r.Out, r.Before, r.After, r.What)
	}
	sb.WriteString("]\n :specials-daz-ftz ;; the same columns, MXCSR 9fc0 loaded\n [")
	for i, r := range dazRows {
		if i > 0 {
			sb.WriteString("\n  ")
		}
		fmt.Fprintf(&sb, "[\"%08x\" \"%08x\" \"%04x\" \"%04x\" %q]", r.X, r.Out, r.Before, r.After, r.What)
	}
	sb.WriteString("]\n")
	fmt.Fprintf(&sb, " :rules-errors [")
	for i, e := range ruleErrs {
		if i > 0 {
			sb.WriteString("\n                ")
		}
		fmt.Fprintf(&sb, "%q", e)
	}
	sb.WriteString("]\n")
	fmt.Fprintf(&sb, " :exponent-rule {:exponent-fields [1 254] :inputs %d :differ %d :by-exponent-field {%s}} ;; the positive normals\n",
		counts[0][0], counts[0][1], strings.Join(expDiffer, ", "))
	fmt.Fprintf(&sb, " :sweep {:inputs %d :verdict :%s :differ %d :seconds %.1f :workers %d\n        :by-class {", total, verdict, bad, tSweep.Seconds(), *workers)
	for i, c := range classes {
		if i > 0 {
			sb.WriteByte(' ')
		}
		fmt.Fprintf(&sb, ":%s [%d %d]", c, counts[i][0], counts[i][1])
	}
	sb.WriteString("}\n        :first [")
	for i, m := range first {
		if i > 0 {
			sb.WriteByte(' ')
		}
		fmt.Fprintf(&sb, "[\"%08x\" \"%08x\" \"%08x\"]", m.In, m.CPU, m.Model)
	}
	sb.WriteString("]} ;; [input CPU model]\n")
	fmt.Fprintf(&sb, " :record-seconds %.1f\n :seconds %.1f\n", tRecord.Seconds(), time.Since(t0).Seconds())
	var fl []string
	for f, h := range files {
		fl = append(fl, fmt.Sprintf("%q {:sha256 %q :raw-sha256 %q}", f, h[1], h[0]))
	}
	sort.Strings(fl)
	fmt.Fprintf(&sb, " :files {%s}\n :sources {%s}}\n", strings.Join(fl, "\n         "), strings.Join(src, "\n           "))
	p := filepath.Join(*outDir, *name+".edn")
	if err := os.WriteFile(p, []byte(sb.String()), 0o644); err != nil {
		die("%v", err)
	}
	fmt.Printf("rsqrtrec: wrote %s (sha256 %s)\n", p, sha([]byte(sb.String())))
	os.Exit(status)
}

// blocks is each block of 2^(23-k) mantissas' output (the block's first).
func blocks(v []uint32, k int) []uint32 {
	b := 1 << (23 - k)
	out := make([]uint32, 0, 1<<k)
	for i := 0; i < len(v); i += b {
		out = append(out, v[i])
	}
	return out
}
