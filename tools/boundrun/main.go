// Command boundrun is CR8's proof driver (doc/core/SPEC.md §20.8, bin/core-kernel bound-sample): the boundary programs of
// test/core/bound run through go/arbace/corebound's runtime and its generated adapters.
//
//	boundrun bzip2 CORE SAMPLES [VIA]   bzip2 1.0.8's make-test cases (SAMPLES holds sample{1,2,3}.{ref,bz2}) and clib's
//	                                    test case, through today's bridge (clib, the node program on ci) and through the
//	                                    boundary unit bzip2 over the flat world CORE (bzip2's node program raised, on CR3's
//	                                    evaluator), each output byte for byte against the other bridge's and the files';
//	                                    VIA: clib,unit (default), or nodes (the boundary over the node program on ci) added;
//	                                    then the controls of the table of handles
//	boundrun mixed CORE VIA [--controls]
//	                                    the mixed program test/core/bound/mixed.core: its C side (the file's flat unit on
//	                                    CR3's evaluator, VIA unit; or test/core/bound/mixed.nodes on ci, VIA nodes) and its
//	                                    Scheme side (its bound.side unit, on si's runtime) through the boundary unit mixed;
//	                                    the program's output on stdout; --controls: then the runtime's controls, a line each
//	boundrun cross CORE MODE [--facts FILE] [--controls]
//	                                    the mixed program test/core/bound/cross.core (doc/core/SPEC.md §20.12): MODE core, the
//	                                    one core program (its flat unit on CR3's evaluator, its Scheme side's lowered unit on
//	                                    CR7's evaluator, coremanaged); MODE composed, the two machines joined at the boundary
//	                                    (cross.nodes on ci, cross.scm on si's evaluator); the program's stdout and stderr its
//	                                    own, its status the program's; --facts: the machines each side ran on and the count of
//	                                    what the core run left to a reference machine; --controls (core): then the runtime's
//	                                    controls, a line each on stdout. CORE_BOUND_CONTROL=pass-escape, pass-longjmp or
//	                                    pass-reentry turns one refusal off (a negative control: the output then differs);
//	                                    crash-escape makes the managed world fail as it delivers an escape (an internal
//	                                    failure: status 70, never the refusal); fallback-c or fallback-scheme leaves one
//	                                    side of the core run to its reference machine (counted: the row is then never equal)
//	boundrun dump-side CORE OUT         the Scheme side of boundary program CORE (its world's :side, si's core forms) dumped
//	                                    by si's dumper (scm's DumpCore) into OUT, its imports si's primitives
//	boundrun duo CORE MODE [--facts FILE] [--controls]
//	                                    the program test/core/bound/duo.core (doc/core/SPEC.md §36.9), Scheme and OCaml calling
//	                                    each other, C the third world (duo.go), as cross's: MODE core or composed;
//	                                    CORE_BOUND_CONTROL=pass-escape, pass-reentry, depth-N (the limit of
//	                                    calls in flight), swap-args, fallback-c, fallback-scheme or fallback-ocaml
//	boundrun duo-dump CORE OUT          its Scheme side dumped, as dump-side
//	boundrun trio CORE MODE [--facts FILE] [--controls]
//	                                    the program test/core/bound/trio.core (doc/core/SPEC.md §36.13): duo's worlds and
//	                                    JavaScript's, on one agent of jsi's machine (trio.go), as duo's; MODE core (its
//	                                    lowered unit attached by corejs) or composed (jsi's machine alone); the controls
//	                                    duo's and fallback-js
//	boundrun trio-dump CORE SCMOUT JSOUT
//	                                    its Scheme side dumped, as dump-side, and its JavaScript side's IR (jsi lower's print)
//	boundrun quartet CORE MODE [--facts FILE] [--controls]
//	                                    the program test/core/bound/quartet.core (doc/core/SPEC.md §36.16): trio's worlds and
//	                                    Python's, on one interpreter of pyi's machine (quartet.go); MODE core (its lowered unit
//	                                    on corepy's evaluator) or composed (pyi's loop); the controls trio's, fallback-py and
//	                                    py-recursion
//	boundrun quartet-dump CORE SCMOUT JSOUT
//	                                    trio-dump's of quartet
//	boundrun quintet CORE MODE --libs DIR --image DIR [--facts FILE] [--controls]
//	                                    the program test/core/bound/quintet.core (doc/core/SPEC.md §36.25): quartet's worlds and
//	                                    Haskell's, hsi's machine over the library's STG (--libs: the pack haskell-stg-libs, a
//	                                    directory a package; --image: their images, bin/hsi's) (quintet.go); MODE core (its lowered
//	                                    units on the evaluators, Haskell's on corehs's) or composed; compiled, in bound-build --compiled's
//	                                    executable, its sides' packages (Haskell's modules managedc.haskell's, §36.34)
//	boundrun quintet-dump CORE SCMOUT JSOUT
//	                                    trio-dump's of quintet
//	boundrun quintet-aot CORE --libs DIR OUT
//	                                    hsi's generator (hs.GenAOT) over quintet's Haskell side's modules into OUT, a directory a
//	                                    module: the shapes bound-build --compiled registers its compiled closures at (§36.34)
//	boundrun bdiff NAME CORE MODE [--facts FILE] [--libs DIR]
//	                                    a program of bin/core-kernel bound-diff's (doc/core/SPEC.md §53), quartet's worlds over the
//	                                    unit NAME its batch's build registers (bdiff.go, its glue bdiff_units.go); MODE core,
//	                                    composed, or compiled with the sides the batch compiled; a program with a Haskell world
//	                                    (bound-diff --hs, §53.7) as quintet runs, over the library's STG DIR, core or composed
//	boundrun bdiff-dump CORE SCMOUT JSOUT
//	boundrun ocaml-externals (the externals oi implements, sorted)
//	                                    quartet-dump's of a bound-diff program, its imports from Scheme stood in for by primitives
//	boundrun read-control [--broken-reference] FILE...
//	                                    each text read by the five worlds linked here, held to coreread's reading (readcontrol.go)
//	boundrun expect FILE DIR            the hand-written expectation FILE (test/core/bound/cross.expect: (status N), (out
//	                                    LINE CAUSE), (err LINE CAUSE), (refused KIND ...)) written as DIR/expect.{out,err,
//	                                    status,refused}, the texts a run's are compared with
//
// The exit status is 0 when every case holds and every control is refused with its message.
package main

import (
	"bytes"
	"crypto/sha256"
	"fmt"
	"os"
	"runtime/debug"
	"strconv"
	"strings"
	"time"

	"arbace/clib"
	"arbace/clib/bzip2"
	"arbace/corebound"
	"arbace/coremanaged"
	"arbace/coreunits"
	"arbace/scm"
)

func main() {
	// Go's stack limit raised to Go's own ceiling (the review of cr12-depth-1222, finding 1; doc/core/BACKEND-PILOT.md §33): the
	// default, 1,000,000,000 bytes, lets a goroutine's stack reach only 512 MiB, since a stack doubles and 1 GiB is over it, and the
	// calls that run on Go's stack (corebound's evaluator of a C side, as flatrun's) need up to about
	// 1.8 KB a frame to coreflat.MaxDepth (1<<18). The runtime's ceiling is twice the default (maxstackceiling), so 1 GiB is usable.
	debug.SetMaxStack(2000000000)
	if len(os.Args) == 2 && os.Args[1] == "ocaml-externals" {
		printExternals()
		return
	}
	if len(os.Args) < 3 {
		fmt.Fprintln(os.Stderr, "boundrun bzip2 CORE SAMPLES [VIA] | mixed CORE VIA [--controls]")
		os.Exit(2)
	}
	ok := false
	switch os.Args[1] {
	case "bzip2":
		via := "clib,unit"
		if len(os.Args) > 4 {
			via = os.Args[4]
		}
		ok = runBzip2(os.Args[2], os.Args[3], strings.Split(via, ","))
	case "mixed":
		if len(os.Args) < 4 {
			fmt.Fprintln(os.Stderr, "boundrun mixed CORE VIA [--controls]")
			os.Exit(2)
		}
		ok = runMixed(os.Args[2], os.Args[3], len(os.Args) > 4 && os.Args[4] == "--controls")
	case "duo":
		if len(os.Args) < 4 {
			fmt.Fprintln(os.Stderr, "boundrun duo CORE MODE [--facts FILE] [--controls]")
			os.Exit(2)
		}
		facts, controls := "", false
		for i := 4; i < len(os.Args); i++ {
			switch {
			case os.Args[i] == "--controls":
				controls = true
			case os.Args[i] == "--facts" && i+1 < len(os.Args):
				i++
				facts = os.Args[i]
			}
		}
		os.Exit(runProgram("duo", os.Args[2], os.Args[3], facts, controls, runDuo))
	case "trio":
		if len(os.Args) < 4 {
			fmt.Fprintln(os.Stderr, "boundrun trio CORE MODE [--facts FILE] [--controls]")
			os.Exit(2)
		}
		facts, controls := "", false
		for i := 4; i < len(os.Args); i++ {
			switch {
			case os.Args[i] == "--controls":
				controls = true
			case os.Args[i] == "--facts" && i+1 < len(os.Args):
				i++
				facts = os.Args[i]
			}
		}
		os.Exit(runProgram("trio", os.Args[2], os.Args[3], facts, controls, runTrio))
	case "trio-dump":
		if len(os.Args) < 5 {
			fmt.Fprintln(os.Stderr, "boundrun trio-dump CORE SCMOUT JSOUT")
			os.Exit(2)
		}
		ok = dumpTrio(os.Args[2], os.Args[3], os.Args[4])
	case "quartet":
		if len(os.Args) < 4 {
			fmt.Fprintln(os.Stderr, "boundrun quartet CORE MODE [--facts FILE] [--controls]")
			os.Exit(2)
		}
		facts, controls := "", false
		for i := 4; i < len(os.Args); i++ {
			switch {
			case os.Args[i] == "--controls":
				controls = true
			case os.Args[i] == "--facts" && i+1 < len(os.Args):
				i++
				facts = os.Args[i]
			}
		}
		os.Exit(runProgram("quartet", os.Args[2], os.Args[3], facts, controls, runQuartet))
	case "quartet-dump":
		if len(os.Args) < 5 {
			fmt.Fprintln(os.Stderr, "boundrun quartet-dump CORE SCMOUT JSOUT")
			os.Exit(2)
		}
		ok = dumpQuartet(os.Args[2], os.Args[3], os.Args[4])
	case "quintet":
		if len(os.Args) < 4 {
			fmt.Fprintln(os.Stderr, "boundrun quintet CORE MODE --libs DIR --image DIR [--facts FILE] [--controls]")
			os.Exit(2)
		}
		var o quintetRun
		for i := 4; i < len(os.Args); i++ {
			at := map[string]*string{"--libs": &o.libs, "--image": &o.image, "--facts": &o.facts}[os.Args[i]]
			switch {
			case os.Args[i] == "--controls":
				o.controls = true
			case at != nil && i+1 < len(os.Args):
				i++
				*at = os.Args[i]
			default:
				fmt.Fprintln(os.Stderr, "boundrun quintet: no option", os.Args[i])
				os.Exit(2)
			}
		}
		// the mode compiled (bound-build --compiled's executable) as the others': the sides' packages, Haskell's among them (§36.34)
		os.Exit(runProgram("quintet", os.Args[2], os.Args[3], o.facts, o.controls, func(path, mode, facts string, controls bool) int {
			o.facts, o.controls = facts, controls
			return runQuintet(path, mode, o)
		}))
	case "quintet-aot":
		if len(os.Args) < 6 || os.Args[3] != "--libs" {
			fmt.Fprintln(os.Stderr, "boundrun quintet-aot CORE --libs DIR OUT")
			os.Exit(2)
		}
		ok = aotQuintet(os.Args[2], os.Args[4], os.Args[5])
	case "quintet-dump":
		if len(os.Args) < 5 {
			fmt.Fprintln(os.Stderr, "boundrun quintet-dump CORE SCMOUT JSOUT")
			os.Exit(2)
		}
		ok = dumpQuintet(os.Args[2], os.Args[3], os.Args[4])
	case "duo-dump":
		if len(os.Args) < 4 {
			fmt.Fprintln(os.Stderr, "boundrun duo-dump CORE OUT")
			os.Exit(2)
		}
		ok = dumpDuo(os.Args[2], os.Args[3])
	case "cross":
		if len(os.Args) < 4 {
			fmt.Fprintln(os.Stderr, "boundrun cross CORE MODE [--facts FILE] [--controls]")
			os.Exit(2)
		}
		facts, controls := "", false
		for i := 4; i < len(os.Args); i++ {
			switch {
			case os.Args[i] == "--facts" && i+1 < len(os.Args):
				facts = os.Args[i+1]
				i++
			case os.Args[i] == "--controls":
				controls = true
			default:
				fmt.Fprintln(os.Stderr, "boundrun cross: no option", os.Args[i])
				os.Exit(2)
			}
		}
		os.Exit(runCross(os.Args[2], os.Args[3], facts, controls))
	case "read-control":
		os.Exit(readControl(os.Args[2:]))
	case "expect":
		if len(os.Args) < 4 {
			fmt.Fprintln(os.Stderr, "boundrun expect FILE DIR")
			os.Exit(2)
		}
		ok = writeExpect(os.Args[2], os.Args[3])
	case "bdiff":
		if len(os.Args) < 5 {
			fmt.Fprintln(os.Stderr, "boundrun bdiff NAME CORE MODE [--facts FILE] [--libs DIR]")
			os.Exit(2)
		}
		facts, libs := "", ""
		for i := 5; i+1 < len(os.Args); i += 2 {
			switch os.Args[i] {
			case "--facts":
				facts = os.Args[i+1]
			case "--libs":
				libs = os.Args[i+1]
			default:
				fmt.Fprintln(os.Stderr, "boundrun bdiff: no option", os.Args[i])
				os.Exit(2)
			}
		}
		os.Exit(runBdiff(os.Args[2], os.Args[3], os.Args[4], facts, libs))
	case "bdiff-dump":
		if len(os.Args) < 5 {
			fmt.Fprintln(os.Stderr, "boundrun bdiff-dump CORE SCMOUT JSOUT")
			os.Exit(2)
		}
		ok = dumpBdiff(os.Args[2], os.Args[3], os.Args[4])
	case "dump-side":
		if len(os.Args) < 4 {
			fmt.Fprintln(os.Stderr, "boundrun dump-side CORE OUT")
			os.Exit(2)
		}
		ok = dumpSide(os.Args[2], os.Args[3])
	default:
		fmt.Fprintln(os.Stderr, "boundrun: no mode", os.Args[1])
		os.Exit(2)
	}
	if !ok {
		os.Exit(1)
	}
}

// trapOf runs f and gives the boundary's trap it raised, or nil.
func trapOf(f func()) (t *corebound.Trap) {
	defer func() {
		if r := recover(); r != nil {
			if x, isTrap := r.(*corebound.Trap); isTrap {
				t = x
				return
			}
			panic(r)
		}
	}()
	f()
	return nil
}

// control runs f, which must raise the trap whose message contains want.
func control(name, want string, f func()) bool {
	t := trapOf(f)
	switch {
	case t == nil:
		fmt.Printf("   FAIL control %s: no trap (want %q)\n", name, want)
		return false
	case !strings.Contains(t.Error(), want):
		fmt.Printf("   FAIL control %s: trapped %q, want %q\n", name, t.Error(), want)
		return false
	}
	fmt.Printf("   ok   control %s: refused: %s\n", name, t.Error())
	return true
}

// ---------------------------------------------------------------------------------------------------------------
// bzip2

const (
	bzRun       = 0
	bzFinish    = 2
	bzOK        = 0
	bzRunOK     = 1
	bzFinishOK  = 3
	bzStreamEnd = 4
	chunk       = 1 << 16
)

// bridge is bzip2's stream API through one bridge.
type bridge interface {
	compress(in []byte, level, work int) ([]byte, error)
	decompress(in []byte, small int) ([]byte, error)
}

// clibBridge is today's bridge, pybz2's: the library's node program on ci through clib, its stream a malloc'd block whose
// fields the glue writes by their offsets.
type clibBridge struct{ l *clib.Lib }

func (c clibBridge) compress(in []byte, level, work int) ([]byte, error) {
	l := c.l
	s := l.Malloc(80)
	l.M.Fill(s, 0, 80)
	defer l.Free(s)
	if r := int32(l.Call("BZ2_bzCompressInit", int64(s), int64(level), 0, int64(work))); r != bzOK {
		return nil, fmt.Errorf("BZ2_bzCompressInit %d", r)
	}
	defer l.Call("BZ2_bzCompressEnd", int64(s))
	ip := l.Malloc(uint64(len(in)) + 1)
	defer l.Free(ip)
	l.Write(ip, in)
	op := l.Malloc(chunk)
	defer l.Free(op)
	l.Store64(s, ip)
	l.Store32(s+8, uint32(len(in)))
	var out []byte
	for {
		l.Store64(s+24, op)
		l.Store32(s+32, chunk)
		r := int32(l.Call("BZ2_bzCompress", int64(s), bzFinish))
		out = append(out, l.Read(op, uint64(chunk-l.Load32(s+32)))...)
		if r == bzStreamEnd {
			return out, nil
		}
		if r != bzFinishOK {
			return nil, fmt.Errorf("BZ2_bzCompress %d", r)
		}
	}
}

func (c clibBridge) decompress(in []byte, small int) ([]byte, error) {
	l := c.l
	s := l.Malloc(80)
	l.M.Fill(s, 0, 80)
	defer l.Free(s)
	if r := int32(l.Call("BZ2_bzDecompressInit", int64(s), 0, int64(small))); r != bzOK {
		return nil, fmt.Errorf("BZ2_bzDecompressInit %d", r)
	}
	defer l.Call("BZ2_bzDecompressEnd", int64(s))
	ip := l.Malloc(uint64(len(in)) + 1)
	defer l.Free(ip)
	l.Write(ip, in)
	op := l.Malloc(chunk)
	defer l.Free(op)
	l.Store64(s, ip)
	l.Store32(s+8, uint32(len(in)))
	var out []byte
	for {
		l.Store64(s+24, op)
		l.Store32(s+32, chunk)
		r := int32(l.Call("BZ2_bzDecompress", int64(s)))
		got := chunk - l.Load32(s+32)
		out = append(out, l.Read(op, uint64(got))...)
		if r == bzStreamEnd {
			return out, nil
		}
		if r != bzOK {
			return nil, fmt.Errorf("BZ2_bzDecompress %d", r)
		}
		if got == 0 && l.Load32(s+8) == 0 {
			return nil, fmt.Errorf("BZ2_bzDecompress: truncated")
		}
	}
}

// coreBridge is the boundary unit bzip2 (test/core/bound/bzip2.core) over a flat world: the stream an own handle of
// the flat resource bz_stream, the input and each output chunk Go arrays pinned into the world (no copy), the stream's
// fields written through a view at the offsets the library reports (pybz2_layout), every call through the generated
// adapters with the locks its import declares.
type coreBridge struct {
	bz              *corebound.Bzip2
	nextIn, availIn uint64
	nextOut, avOut  uint64
}

const op = "boundrun"

func newCoreBridge(w *corebound.World) *coreBridge {
	bz := corebound.NewBzip2(w)
	w.B.Acquire(op, "py/gil")
	c := &coreBridge{bz: bz}
	if n := bz.I_pybz2_layout(0); n != 80 {
		panic(fmt.Sprintf("sizeof(bz_stream) %d", n))
	}
	c.nextIn, c.availIn = uint64(bz.I_pybz2_layout(1)), uint64(bz.I_pybz2_layout(2))
	c.nextOut, c.avOut = uint64(bz.I_pybz2_layout(5)), uint64(bz.I_pybz2_layout(6))
	return c
}

func (c *coreBridge) run(in []byte, init func(s corebound.Handle) int64, step func(s corebound.Handle) int64, end func(s corebound.Handle) int64, ok int64) (out []byte, err error) {
	w := c.bz.W
	s := c.bz.New_bz_stream()
	defer w.B.Drop(op, s, "bz_stream")
	if r := init(s); r != bzOK {
		return nil, fmt.Errorf("init %d", r)
	}
	defer end(s)
	v := w.View(op, s, "bz_stream")
	pin := w.NewPin(in)
	defer w.B.Drop(op, pin, "pin")
	v.StoreAddr(c.nextIn, pin, "pin", 0)
	v.Store32(c.availIn, uint32(len(in)))
	for {
		buf := make([]byte, chunk)
		h := w.NewPin(buf)
		v.StoreAddr(c.nextOut, h, "pin", 0)
		v.Store32(c.avOut, chunk)
		r := step(s)
		got := chunk - v.Load32(c.avOut)
		w.B.Drop(op, h, "pin")
		out = append(out, buf[:got]...)
		if r == bzStreamEnd {
			return out, nil
		}
		if r != ok {
			return nil, fmt.Errorf("step %d", r)
		}
		if got == 0 && v.Load32(c.availIn) == 0 && ok == bzOK {
			return nil, fmt.Errorf("truncated")
		}
	}
}

func (c *coreBridge) compress(in []byte, level, work int) ([]byte, error) {
	bz := c.bz
	return c.run(in,
		func(s corebound.Handle) int64 { return bz.I_BZ2_bzCompressInit(s, int64(level), 0, int64(work)) },
		func(s corebound.Handle) int64 { return bz.I_BZ2_bzCompress(s, bzFinish) },
		bz.I_BZ2_bzCompressEnd, bzFinishOK)
}

func (c *coreBridge) decompress(in []byte, small int) ([]byte, error) {
	bz := c.bz
	return c.run(in,
		func(s corebound.Handle) int64 { return bz.I_BZ2_bzDecompressInit(s, 0, int64(small)) },
		bz.I_BZ2_bzDecompress, bz.I_BZ2_bzDecompressEnd, bzOK)
}

func sum(b []byte) string { return fmt.Sprintf("%x", sha256.Sum256(b))[:16] }

func runBzip2(core, samples string, via []string) bool {
	ok := true
	type named struct {
		name string
		b    bridge
		w    *corebound.World
	}
	var bs []named
	for _, v := range via {
		t0 := time.Now()
		switch v {
		case "clib":
			bs = append(bs, named{"clib", clibBridge{clib.Open("bzip2", bzip2.Nodes)}, nil})
		case "unit":
			text, err := os.ReadFile(core)
			if err != nil {
				fmt.Println("boundrun:", err)
				return false
			}
			w, err := corebound.OpenUnit("bzip2", string(text), corebound.NewBoundary())
			if err != nil {
				fmt.Println("boundrun: loading the flat unit:", err)
				return false
			}
			bs = append(bs, named{"unit", newCoreBridge(w), w})
		case "nodes":
			w, err := corebound.OpenNodes("bzip2", bzip2.Nodes, corebound.NewBoundary())
			if err != nil {
				fmt.Println("boundrun:", err)
				return false
			}
			bs = append(bs, named{"nodes", newCoreBridge(w), w})
		default:
			fmt.Println("boundrun: no bridge", v)
			return false
		}
		fmt.Printf("   --   %s opened in %d ms\n", v, time.Since(t0).Milliseconds())
	}
	read := func(f string) []byte {
		b, err := os.ReadFile(samples + "/" + f)
		if err != nil {
			fmt.Println("boundrun:", err)
			os.Exit(1)
		}
		return b
	}
	type kase struct {
		name  string
		want  []byte // nil: the bridges agree with one another only
		check func(out []byte) bool
		run   func(b bridge) ([]byte, error)
	}
	var cases []kase
	for i, n := range []string{"1", "2", "3"} {
		level := i + 1
		ref, bz := read("sample"+n+".ref"), read("sample"+n+".bz2")
		cases = append(cases, kase{name: fmt.Sprintf("compress sample%s.ref -%d", n, level), want: bz,
			run: func(b bridge) ([]byte, error) { return b.compress(ref, level, 30) }})
	}
	for _, n := range []string{"1", "2", "3"} {
		ref, bz := read("sample"+n+".ref"), read("sample"+n+".bz2")
		small := 0
		if n == "3" {
			small = 1
		}
		nm := "decompress sample" + n + ".bz2"
		if small == 1 {
			nm += " -s"
		}
		cases = append(cases, kase{name: nm, want: ref, run: func(b bridge) ([]byte, error) { return b.decompress(bz, small) }})
	}
	hello := []byte("hello hello hello hello, bzip2\n")
	cases = append(cases, kase{name: "clib_test's TestBzip2 (compress -9, then back)", run: func(b bridge) ([]byte, error) {
		z, err := b.compress(hello, 9, 0)
		if err != nil {
			return nil, err
		}
		back, err := b.decompress(z, 0)
		if err != nil {
			return nil, err
		}
		if !bytes.Equal(back, hello) {
			return nil, fmt.Errorf("decompressed %q", back)
		}
		return z, nil
	}})
	for _, k := range cases {
		var first []byte
		var line []string
		good := true
		for i, b := range bs {
			t0 := time.Now()
			var out []byte
			var err error
			if t := trapOf(func() { out, err = k.run(b.b) }); t != nil {
				err = t
			}
			ms := time.Since(t0).Milliseconds()
			switch {
			case err != nil:
				good = false
				line = append(line, fmt.Sprintf("%s: %v", b.name, err))
				continue
			case k.want != nil && !bytes.Equal(out, k.want):
				good = false
				line = append(line, fmt.Sprintf("%s: %d bytes %s, not the file's", b.name, len(out), sum(out)))
			case i > 0 && !bytes.Equal(out, first):
				good = false
				line = append(line, fmt.Sprintf("%s: %d bytes %s, not %s's", b.name, len(out), sum(out), bs[0].name))
			default:
				line = append(line, fmt.Sprintf("%s %d bytes %s in %d ms", b.name, len(out), sum(out), ms))
			}
			if i == 0 {
				first = out
			}
		}
		mark := "   ok   "
		if !good {
			mark, ok = "   FAIL ", false
		}
		same := "the same bytes"
		if k.want != nil {
			same = "the file's bytes"
		}
		fmt.Printf("%s%s: %s (%s)\n", mark, k.name, strings.Join(line, "; "), same)
	}
	for _, b := range bs {
		if b.w == nil {
			continue
		}
		cb := b.b.(*coreBridge)
		w := b.w
		ok = control(b.name+" own-freed-twice", "freed twice", func() {
			s := cb.bz.New_bz_stream()
			w.B.Drop(op, s, "bz_stream")
			w.B.Drop(op, s, "bz_stream")
		}) && ok
		ok = control(b.name+" freed-then-used", "used after it was freed", func() {
			s := cb.bz.New_bz_stream()
			w.B.Drop(op, s, "bz_stream")
			cb.bz.I_BZ2_bzCompressEnd(s)
		}) && ok
		ok = control(b.name+" s32-range", "1099511627776 is not a s32", func() {
			s := cb.bz.New_bz_stream()
			defer w.B.Drop(op, s, "bz_stream")
			cb.bz.I_BZ2_bzCompressInit(s, 1<<40, 0, 0)
		}) && ok
		ok = control(b.name+" view-bounds", "past its 80 bytes", func() {
			s := cb.bz.New_bz_stream()
			defer w.B.Drop(op, s, "bz_stream")
			w.View(op, s, "bz_stream").Store64(76, 0)
		}) && ok
		if n := w.B.Live(""); n != 0 {
			fmt.Printf("   FAIL %s leak check: %d handles live\n", b.name, n)
			ok = false
		} else {
			fmt.Printf("   ok   %s leak check: no handle live; locks held %v\n", b.name, w.B.Held())
		}
	}
	return ok
}

// ---------------------------------------------------------------------------------------------------------------
// the mixed program

// sideForms is the Scheme text of the bound.side unit of the program's text: its :forms string.
func sideForms(text string) (string, error) {
	i := strings.Index(text, "bound.side")
	if i < 0 {
		return "", fmt.Errorf("no bound.side")
	}
	j := strings.Index(text[i:], ":forms \"")
	if j < 0 {
		return "", fmt.Errorf("bound.side has no :forms")
	}
	s := text[i+j+len(":forms "):]
	k := 1
	for ; k < len(s); k++ {
		if s[k] == '\\' {
			k++
			continue
		}
		if s[k] == '"' {
			break
		}
	}
	return strconv.Unquote(s[:k+1])
}

// flatUnit is the program's flat unit: its first unit, which must be C's.
func flatUnit(text string) (string, error) {
	if !strings.HasPrefix(text, "(core/unit {") || !strings.Contains(text[:strings.Index(text, "\n")], ":crop :c ") {
		return "", fmt.Errorf("the program's first unit is no flat unit")
	}
	end := strings.Index(text, "\n(core/unit ")
	if end < 0 {
		return "", fmt.Errorf("the program has one unit")
	}
	return text[:end+1], nil
}

// toScheme is an import's result as a Scheme value.
func toScheme(t string, x any) any {
	switch v := x.(type) {
	case string:
		return scm.Str(v)
	case bool:
		return v
	case int64:
		return v
	}
	_ = t
	return x
}

// fromScheme is a Scheme value as an interface value of type t.
func fromScheme(name, t string, x any) any {
	switch {
	case t == "string":
		if s, isStr := x.(*scm.String); isStr {
			return string(s.R)
		}
	case t == "bytes" || t == "(pinned bytes)":
		if b, isBV := x.(*scm.Bytevector); isBV {
			return b.B
		}
	case strings.HasPrefix(t, "(borrow ") || strings.HasPrefix(t, "(own "):
		return x
	case t == "bool":
		return x != false
	default:
		if n, isInt := x.(int64); isInt {
			return n
		}
	}
	// a wrong argument is the program's condition, as handleOf's (review 798 L1), never a Go panic of the driver's
	scm.Violation(scm.CondAssertion, name, fmt.Sprintf("a %T is no %s", x, t))
	return nil
}

func runMixed(path, via string, controls bool) bool {
	raw, err := os.ReadFile(path)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	text := string(raw)
	side, err := sideForms(text)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	b := corebound.NewBoundary()
	var w *corebound.World
	switch via {
	case "unit":
		u, err := flatUnit(text)
		if err == nil {
			w, err = corebound.OpenUnit("mixed", u, b)
		}
		if err != nil {
			fmt.Fprintln(os.Stderr, "boundrun:", err)
			return false
		}
	case "nodes":
		nodes, err := os.ReadFile(strings.TrimSuffix(path, ".core") + ".nodes")
		if err == nil {
			w, err = corebound.OpenNodes("mixed", string(nodes), b)
		}
		if err != nil {
			fmt.Fprintln(os.Stderr, "boundrun:", err)
			return false
		}
	default:
		fmt.Fprintln(os.Stderr, "boundrun: no world", via)
		return false
	}
	mx := coreunits.NewMixed(w)
	m := scm.NewM()
	// the export: C's scm_apply1 answered by the Scheme procedure its borrow handle holds
	mx.X_scm_apply1(func(args []any) any { return m.Call(args[0], args[1]) })
	// the imports: each a Scheme primitive of its name, its arguments and result converted by its signature
	for _, name := range mx.Imports() {
		name := name
		ps, rs := mx.Sig(name)
		scm.Def(name, len(ps), len(ps), func(a []any) any {
			args := make([]any, len(a))
			for i, x := range a {
				args[i] = fromScheme(name, ps[i], x)
			}
			r := mx.Invoke(name, args)
			if len(rs) == 0 {
				return scm.Unspec
			}
			return toScheme(rs[0], r)
		})
	}
	b.Acquire(op, "scheme/machine")
	for _, f := range scm.ReadAllString(side) {
		m.Eval(f)
	}
	scm.FlushAll()
	if !controls {
		return true
	}
	ok := true
	ok = control("borrow-after-call", "used after its call returned", func() { mx.I_c_use_kept(5) }) && ok
	ok = control("lone-surrogate", "a lone surrogate U+D800 at byte 5 of a string for scheme, which requires Unicode scalar values",
		func() { mx.I_c_greeting(1) }) && ok
	ok = control("own-freed-twice", "own handle", func() {
		h := w.NewPin([]byte("abc"))
		b.Drop(op, h, "pin")
		b.Drop(op, h, "pin")
	}) && ok
	ok = control("borrow-dropped", "cannot be dropped", func() {
		b.Enter()
		defer b.Leave()
		b.Drop(op, b.Lend(op, "proc", "x", 0, 0), "proc")
	}) && ok
	ok = control("lock-not-held", "called without lock scheme/machine held", func() {
		b.Release(op, "scheme/machine")
		defer b.Acquire(op, "scheme/machine")
		mx.I_c_adler([]byte("x"))
	}) && ok
	ok = control("lock-order", "acquires lock scheme/machine (order 1) while holding c/thread (order 2)", func() {
		b.Release(op, "scheme/machine")
		b.Acquire(op, "c/thread")
		defer func() { b.Release(op, "c/thread"); b.Acquire(op, "scheme/machine") }()
		b.Acquire(op, "scheme/machine")
	}) && ok
	// after the traps, the program goes on: the boundary's state restored by each call's return
	if r := mx.I_c_map_sum(m.Eval(scm.ReadAllString("(lambda (x) x)")[0]), 4); r != 10 {
		fmt.Printf("   FAIL after the controls: c_map_sum gave %d, not 10\n", r)
		ok = false
	} else {
		fmt.Printf("   ok   after the controls: c_map_sum of the identity over 1..4 is 10\n")
	}
	if n := b.Live(""); n != 0 {
		fmt.Printf("   FAIL leak check: %d handles live\n", n)
		ok = false
	} else {
		fmt.Printf("   ok   leak check: no handle live after the controls; locks held %v\n", b.Held())
	}
	return ok
}

// ---------------------------------------------------------------------------------------------------------------
// cross: the mixed program as one core program (doc/core/SPEC.md §20.12)

// unitOf is the unit of the program text whose header's :source has crop, else "".
func unitOf(text, crop string) string {
	parts := strings.Split(text, "\n(core/unit ")
	for i, p := range parts {
		if i > 0 {
			p = "(core/unit " + p
		}
		head := p
		if j := strings.Index(p, "\n"); j >= 0 {
			head = p[:j]
		}
		if strings.Contains(head, ":crop "+crop+" ") || strings.Contains(head, ":crop "+crop+"}") {
			if !strings.HasSuffix(p, "\n") {
				p += "\n"
			}
			return p
		}
	}
	return ""
}

// attrOf is the string attribute key of the boundary unit's world name (its first bound.world op whose :sym_name is name).
func attrOf(text, world, key string) string {
	for _, line := range strings.Split(text, "\n") {
		if strings.HasPrefix(line, "(op [] bound.world ") && strings.Contains(line, ":sym_name \""+world+"\"") {
			i := strings.Index(line, key+" \"")
			if i < 0 {
				return ""
			}
			s := line[i+len(key)+1:]
			j := strings.Index(s[1:], "\"")
			return s[1 : j+1]
		}
	}
	return ""
}

// rootOf is the checkout holding the program file path (its test/core/bound/ directory's root).
func rootOf(path string) string {
	abs, _ := os.Getwd()
	if strings.HasPrefix(path, "/") {
		abs = path
	} else {
		abs = abs + "/" + path
	}
	if i := strings.LastIndex(abs, "/test/core/bound/"); i >= 0 {
		return abs[:i]
	}
	return "."
}

// glue is the Scheme world's half of the boundary unit cross: each import a primitive of si's machine (a control primitive:
// it runs on the machine that calls it), drop_acc, and each export answered by the Scheme procedure of its name. A boundary's
// trap reaching Scheme is a condition raised where the import was called, the machine's run as it was there (CR8-M4).
type glue struct {
	x       *coreunits.Cross
	m       *scm.M
	reentry bool // the re-entry refusal (CR8-M2) asked of the runtime (Entry.Reenter); off: CORE_BOUND_CONTROL=pass-reentry
	crash   bool // CORE_BOUND_CONTROL=crash-escape: the managed world fails as an escape leaves an export's procedure
}

// call runs f, the boundary's side of a primitive: a trap of the boundary's is raised as a Scheme condition on the run as it
// was when the primitive was called, the extents a refused exit left first (leave). Any other panic goes on unchanged.
func (g *glue) call(m *scm.M, f func() any) (res any, done bool) {
	g.m = m
	saved := m.SwapRun(scm.RunState{})
	m.SwapRun(saved)
	defer func() {
		if r := recover(); r != nil {
			if t, isTrap := r.(*corebound.Trap); isTrap {
				leave(m, saved)
				scm.Violation(scm.CondError, "", t.Error())
			}
			panic(r)
		}
	}()
	return f(), true
}

// leave puts the machine's run back as it was at the import (saved), first leaving the Scheme extents a refused non-local exit
// left between its point and the export (CR8-M2, review 798 M1): their after thunks run, innermost first, as control reaches
// the export, up to the wind list of the import's call and none beyond it (the machine's WindTo, on a nested run).
func leave(m *scm.M, saved scm.RunState) {
	at := m.W
	m.SwapRun(saved)
	if target := m.W; at != target {
		m.W = at
		m.Call(&scm.Prim{Name: "bound-leave-extents", Ctl: func(m *scm.M, _ []any) (any, bool) { return m.WindTo(target) }})
		m.W = target
	}
}

func handleOf(name, t string, x any) corebound.Handle {
	if h, isH := x.(corebound.Handle); isH {
		return h
	}
	scm.Violation(scm.CondAssertion, name, "a "+fmt.Sprintf("%T", x)+" is no "+t)
	return 0
}

func (g *glue) install(names []string, sig func(string) ([]string, []string)) {
	for _, name := range names {
		name := name
		ps, rs := sig(name)
		scm.Def(name, len(ps), len(ps), nil).Ctl = func(m *scm.M, a []any) (any, bool) {
			return g.call(m, func() any {
				args := make([]any, len(a))
				for i, v := range a {
					if strings.HasPrefix(ps[i], "(borrow \"acc\")") || strings.HasPrefix(ps[i], "(own \"acc\")") {
						args[i] = handleOf(name, ps[i], v)
					} else {
						args[i] = fromScheme(name, ps[i], v)
					}
				}
				r := g.x.Invoke(name, args)
				if len(rs) == 0 {
					return scm.Unspec
				}
				return toScheme(rs[0], r)
			})
		}
	}
	scm.Def("drop_acc", 1, 1, nil).Ctl = func(m *scm.M, a []any) (any, bool) {
		return g.call(m, func() any {
			g.x.Drop_acc(handleOf("drop_acc", "(own \"acc\")", a[0]))
			return scm.Unspec
		})
	}
	g.x.X_scm_apply1(func(args []any) any { return g.export("scm_apply1", args) })
	g.x.X_scm_report(func(args []any) any { return g.export("scm_report", args) })
}

// export calls the Scheme procedure name with args inside a dynamic-wind whose before asks the runtime's entry of the export's
// call (corebound's Entry) whether control may come back into it: a continuation captured under the flat world's frames
// re-entering them after the call returned is the runtime's refusal (CR8-M2), raised here as a condition.
func (g *glue) export(name string, args []any) any {
	m := g.m
	e := g.x.W.B.Entry()
	proc := scm.GlobalRef(m.LocOf(scm.Intern(name)))
	before := &scm.Prim{Name: "bound-enter", Fn: func([]any) any {
		if g.reentry && e != nil {
			func() {
				defer func() {
					if r := recover(); r != nil {
						if t, isTrap := r.(*corebound.Trap); isTrap {
							scm.Violation(scm.CondError, "", t.Error())
						}
						panic(r)
					}
				}()
				e.Reenter()
			}()
		}
		return scm.Unspec
	}}
	after := &scm.Prim{Name: "bound-leave", Fn: func([]any) any { return scm.Unspec }}
	thunk := &scm.Prim{Name: "bound-call", Ctl: func(m *scm.M, _ []any) (any, bool) { return m.Apply(proc, args) }}
	if g.crash {
		defer func() {
			if r := recover(); r != nil {
				if scm.IsEscape(r) {
					panic(fmt.Errorf("control crash-escape: the managed world failed as it delivered an escape"))
				}
				panic(r)
			}
		}()
	}
	return m.Call(scm.LookupPrim("dynamic-wind"), before, thunk, after)
}

// crossWorld opens the flat world of program text: its flat unit on CR3's evaluator (core), else its node program on ci.
func crossWorld(text, root string, core bool, b *corebound.Boundary) (*corebound.World, error) {
	if core {
		u := unitOf(text, ":c")
		if u == "" {
			return nil, fmt.Errorf("the program has no flat unit")
		}
		return corebound.OpenUnit("c", u, b)
	}
	nodes, err := os.ReadFile(root + "/" + attrOf(text, "c", ":nodes"))
	if err != nil {
		return nil, err
	}
	return corebound.OpenNodes("c", string(nodes), b)
}

func dumpSide(path, out string) bool {
	raw, err := os.ReadFile(path)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	text, root := string(raw), rootOf(path)
	b := corebound.NewBoundary()
	w, err := crossWorld(text, root, false, b)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	x := coreunits.NewCross(w)
	g := &glue{x: x, reentry: true}
	g.install(x.Imports(), x.Sig)
	return writeDump(text, root, out)
}

// writeDump writes the dump of the program text's Scheme side, its primitives the running si's.
func writeDump(text, root, out string) bool {
	side, err := os.ReadFile(root + "/" + attrOf(text, "scheme", ":side"))
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	m := scm.NewM()
	// the program's mode, as si's light driver writes it before the units (sidriver's --aot-dump)
	d := fmt.Sprintf("{:r7rs %v :exp-sign %v ", scm.R7RS, scm.R7RSExpSign) + strings.TrimPrefix(m.DumpCore(scm.ReadAllString(string(side))), "{")
	if err := os.WriteFile(out, []byte(d), 0o644); err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	return true
}

// runCross runs the program in mode core or composed; its status the program's (70: the driver's own failure, or an internal
// failure crossing the boundary).
func runCross(path, mode, facts string, controls bool) int {
	raw, err := os.ReadFile(path)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	text, root := string(raw), rootOf(path)
	core := mode == "core"
	if !core && mode != "composed" {
		fmt.Fprintln(os.Stderr, "boundrun cross: no mode", mode, "(core, composed)")
		return 2
	}
	ctl := os.Getenv("CORE_BOUND_CONTROL")
	compiles0 := scm.Compiles
	// a fallback's negative control: the core run with one side left to its reference machine (fallback-c: the node program
	// on ci; fallback-scheme: the side's forms on si's evaluator), counted in the facts, so its row is never equal
	coreC, coreScheme := core && ctl != "fallback-c", core && ctl != "fallback-scheme"
	b := corebound.NewBoundary()
	w, err := crossWorld(text, root, coreC, b)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	x := coreunits.NewCross(w)
	// a refusal turned off, for its negative control: the recognizers the generated constructor set, changed here
	switch ctl {
	case "pass-escape":
		b.Ends = func(r any) bool { return scm.EndsProgram(r) || scm.IsEscape(r) }
	case "pass-longjmp":
		b.Longjmps = nil
	}
	g := &glue{x: x, reentry: ctl != "pass-reentry", crash: ctl == "crash-escape"}
	g.install(x.Imports(), x.Sig)
	b.Acquire("boundrun", "scheme/machine")
	siForms := 0
	// an internal failure (corebound's Internal, or any panic no world ends the program with) fails the run: status 70, never
	// a refusal or a condition (review 798 H1)
	status := func() (st int) {
		defer func() {
			if r := recover(); r != nil {
				scm.FlushAll()
				fmt.Fprintf(os.Stderr, "boundrun: internal failure: %v\n", r)
				st = 70
			}
		}()
		return runSide(text, root, coreScheme, &siForms)
	}()
	compiles := scm.Compiles - compiles0
	if facts != "" {
		flat, scheme := "ci's node program", "si's evaluator"
		if w.Core {
			flat = "the flat unit on CR3's evaluator"
		}
		if coreScheme {
			scheme = "the lowered unit on CR7's evaluator"
		}
		// what the core run left to a reference machine, measured (review 798 M7): the forms si's compiler compiled during the
		// run (scm.Compiles, every machine's) and the flat world opened on ci's node program (1); the composed run is the
		// reference, its machines the reference machines (0). CR3's control flow (calls, returns, setjmp) is ci's statement
		// machinery (coreflat's load), not counted.
		fb := 0
		if core {
			fb = compiles
			if !w.Core {
				fb++
			}
		}
		refused := strings.Join(b.Refused(), " ")
		if refused == "" {
			refused = "none"
		}
		f := fmt.Sprintf("mode %s\nc %s\nscheme %s\nfallbacks %d\nsi-forms %d\nsi-compiles %d\nrefused %s\nhandles-live %d\nlocks-held %v\n",
			mode, flat, scheme, fb, siForms, compiles, refused, b.Live(""), b.Held())
		os.WriteFile(facts, []byte(f), 0o644)
	}
	if controls {
		if !crossControls(x, b) {
			return 1
		}
	}
	return status
}

// runSide runs the program's Scheme side: its lowered unit on CR7's evaluator (coreScheme), else its forms on si's evaluator,
// each counted in siForms; the program's status (70: the driver's own failure, 72: CR7's trap).
func runSide(text, root string, coreScheme bool, siForms *int) int {
	leftElsewhere("scheme", coreScheme && schemeCompiled() != nil)
	if run := schemeCompiled(); coreScheme && run != nil {
		// its compiled package on si's machine, as the compiled program's main runs it (doc/core/SPEC.md §36.22)
		scm.CommandLine = []string{"cross"}
		scm.GCTune()
		m := scm.NewM()
		return func() (st int) {
			defer func() {
				if r := recover(); r != nil {
					if t, isTrap := r.(*coremanaged.Trap); isTrap {
						scm.FlushAll()
						fmt.Fprintf(os.Stderr, "boundrun: trap: %s\n", t.Msg)
						st = 72
						return
					}
					panic(r)
				}
			}()
			st = scm.Report(func() { run(m) })
			if os.Getenv("CORE_BOUND_CONTROL") == "main-twice" {
				// the review's F7: the side's package runs once; its Main called again, on another machine, is refused by name
				func() {
					defer func() { fmt.Fprintf(os.Stderr, "boundrun: main-twice: %v\n", recover()) }()
					run(scm.NewM())
				}()
			}
			if scm.AtExit != nil {
				scm.AtExit()
			}
			return st
		}()
	}
	if coreScheme {
		su := unitOf(text, ":scheme")
		if su == "" {
			fmt.Fprintln(os.Stderr, "boundrun: the program has no lowered Scheme unit")
			return 70
		}
		u, err := coremanaged.Load(su)
		if err != nil {
			fmt.Fprintln(os.Stderr, "boundrun: refused:", err)
			return 3
		}
		return func() (st int) {
			defer func() {
				if r := recover(); r != nil {
					if t, isTrap := r.(*coremanaged.Trap); isTrap {
						scm.FlushAll()
						fmt.Fprintf(os.Stderr, "boundrun: trap: %s\n", t.Msg)
						st = 72
						return
					}
					panic(r)
				}
			}()
			return coremanaged.Run(u, "", nil, []string{"cross"})
		}()
	}
	side, err := os.ReadFile(root + "/" + attrOf(text, "scheme", ":side"))
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	m := scm.NewM()
	forms := scm.ReadAllString(string(side))
	return scm.Report(func() {
		for _, f := range forms {
			*siForms++
			m.Eval(f)
		}
	})
}

func crossControls(x *coreunits.Cross, b *corebound.Boundary) bool {
	ok := true
	// a handle crossing the wrong way: a Scheme procedure's borrow, sent back by C as an acc's address
	ok = control("wrong-way", "as a borrow of acc: no live own handle of acc holds it", func() {
		x.I_c_report_wrong(scm.LookupPrim("car"))
	}) && ok
	// a nested import called where the C thread is not held (outside a callback)
	ok = control("nested-outside", "called without lock c/thread held", func() {
		x.I_c_acc_total(0)
	}) && ok
	// a top-level import called inside a callback (the C thread already held)
	ok = control("reenter-thread", "acquires lock c/thread, already held", func() {
		b.Acquire("boundrun", "c/thread")
		defer b.Release("boundrun", "c/thread")
		x.I_c_acc_add(0, 1)
	}) && ok
	// a longjmp with no setjmp of the flat world's live (c_bail, no c_try in flight): its frame has returned (review 798 L2)
	ok = control("longjmp-dead", "a longjmp to a frame that returned", func() {
		b.Acquire("boundrun", "c/thread")
		defer b.Release("boundrun", "c/thread")
		x.I_c_bail(3)
	}) && ok
	// the adoption of an address an own handle holds already, of an undeclared resource, of an address the flat world does not
	// map (review 798 M3)
	h := x.New_acc()
	a := int64(b.Addr("boundrun", h, "acc"))
	ok = control("adopt-held", "which own handle", func() { x.W.Adopt("boundrun", "acc", a) }) && ok
	ok = control("adopt-undeclared", "nope is no flat resource of the boundary", func() { x.W.Adopt("boundrun", "nope", a) }) && ok
	ok = control("adopt-unmapped", "are not the flat world's memory", func() { x.W.Adopt("boundrun", "acc", 0x10) }) && ok
	// a drop outside its locks (review 798 M2): the drop enters C as an import does
	ok = control("drop-no-lock", "called without lock scheme/machine held", func() {
		b.Release("boundrun", "scheme/machine")
		defer b.Acquire("boundrun", "scheme/machine")
		x.Drop_acc(h)
	}) && ok
	x.Drop_acc(h)
	if n := b.Live(""); n != 0 {
		fmt.Printf("   FAIL leak check: %d handles live\n", n)
		ok = false
	} else {
		fmt.Printf("   ok   leak check: no handle live after the controls; locks held %v\n", b.Held())
	}
	return ok
}

// writeExpect writes the hand-written expectation file's texts into dir: expect.out and expect.err (each (out LINE CAUSE) or
// (err LINE CAUSE) a line), expect.status, expect.refused (the kinds of (refused KIND ...), none when none).
func writeExpect(file, dir string) bool {
	raw, err := os.ReadFile(file)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	var out, errs, status, refused strings.Builder
	for _, f := range scm.ReadAllString(string(raw)) {
		p, isPair := f.(*scm.Pair)
		if !isPair {
			fmt.Fprintf(os.Stderr, "boundrun expect: %s: a form that is no list\n", file)
			return false
		}
		var xs []string
		for r := p.Cdr; r != any(scm.Null); {
			q, isQ := r.(*scm.Pair)
			if !isQ {
				fmt.Fprintf(os.Stderr, "boundrun expect: %s: an improper list\n", file)
				return false
			}
			switch v := q.Car.(type) {
			case *scm.String:
				xs = append(xs, string(v.R))
			case int64:
				xs = append(xs, strconv.FormatInt(v, 10))
			default:
				xs = append(xs, fmt.Sprint(v))
			}
			r = q.Cdr
		}
		switch p.Car {
		case any(scm.Intern("out")), any(scm.Intern("err")):
			if len(xs) != 2 {
				fmt.Fprintf(os.Stderr, "boundrun expect: %s: (out|err LINE CAUSE) with %d items\n", file, len(xs))
				return false
			}
			if p.Car == any(scm.Intern("out")) {
				out.WriteString(xs[0] + "\n")
			} else {
				errs.WriteString(xs[0] + "\n")
			}
		case any(scm.Intern("status")):
			status.WriteString(strings.Join(xs, " ") + "\n")
		case any(scm.Intern("refused")):
			refused.WriteString(strings.Join(xs, " ") + "\n")
		default:
			fmt.Fprintf(os.Stderr, "boundrun expect: %s: no form %v\n", file, p.Car)
			return false
		}
	}
	if refused.Len() == 0 {
		refused.WriteString("none\n")
	}
	for nm, t := range map[string]string{"out": out.String(), "err": errs.String(), "status": status.String(), "refused": refused.String()} {
		if err := os.WriteFile(dir+"/expect."+nm, []byte(t), 0o644); err != nil {
			fmt.Fprintln(os.Stderr, "boundrun:", err)
			return false
		}
	}
	return true
}
