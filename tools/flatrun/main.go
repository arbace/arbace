// Command flatrun runs a unit of the core's flat dialect (doc/core/SPEC.md §10, §12) on the core's evaluator, go/arbace/coreflat
// over ci's program and crt's memory, as tools/cirun runs a node program; with --nodes it runs a node program on ci itself (the
// oracle, cirun's run in the same executable, so that both share one build). Usage: flatrun [--nodes] [--env] [--mutate M]
// FILE [ARG...]; the program's status is flatrun's, a fault reported on the standard error as "flatrun: fault: ...", flatrun's
// own failures (no file, a refused unit, no entry, a panic of the evaluator's) as "flatrun: internal: ..." with status 70.
// --mutate names one of coreflat's negative controls (coreflat.Mutate): the evaluator's definitions changed one way.
// --native IMAGE (CR12's pilot, doc/core/BACKEND-PILOT.md): the image's functions (arbace.kernel.native's) checked by a64i's decoder,
// mapped and run as their code commands' bodies, the rest evaluated; --native-report FILE writes each function's verdict and runs.
// --native-census FILE (queue 862) writes the steps run by exit, for arbace.kernel.native.census.
// CR12-P9's probe (BACKEND-PILOT.md §14): --gc-probe runs, beside the program, a goroutine calling runtime.GC() every 20 ms,
// one stopping the world as often and one ticking every millisecond, and writes on the standard error their longest wait; --native-poll-budget N sets the back
// edges' countdown (coreflat.PollBudget; a huge one disables the poll, the control), --native-yield return a yield without
// runtime.Gosched. --native-calls off: every call of a native function its evaluator step (no native call within the unit,
// BACKEND-PILOT.md §15; the comparison). --native-nwide off: Go's wide registers of a natively called frame fresh at each of
// its exits (coreflat.NativeNwide, §20, the control of CR12-P37).
// --native-wfree off: the frame of a wide step kept when a longjmp unwinds it (coreflat.NativeWfree, §22.4, the leak row's control).
// --native-arena heap: the native frames' arena a slice of Go's heap, as before native-calls-1223's NC1 (coreflat.NativeArena,
// native-churn's control); refused: taken as a mapping the kernel refused, the small arena of Go's heap (the fallback's row).
// --native-wlheap off: a frame's wide area made as before item 390, on Go's stack when small (coreflat.NativeWlHeap, §23.8,
// native-wlstack's control). --native-stack-move on: the goroutine's stack moved after each step (coreflat.NativeStackMove,
// item 390's stress). --native-ahead off: a function checked at its own first entry from Go alone, every first call of it a step
// (CR12-P44 (a), the comparison), unchecked: its callees' native entries asked for without their checks (a control);
// --native-checks FILE writes the checks made in order (§25). --native-windows off: the four windows' slabs fixed (the stack, the
// data, the heap, the read-only data), every access to another mapping a step (the comparison), stale: a window kept when its
// slab was unmapped (a control), fresh: each entry from Go learns its windows again (the comparison). --native-yield-state gen, ver, sp, top, depth, arena or exits: what a poll's yield and a step that is
// no call leave out, the windows set again or one part of the thread's state (coreflat.NativeYieldDrop, controls). --native-tls off: every thread's native code reads the main thread's thread-local objects
// (coreflat.NativeTLS, §26, llvm-tls's control). --native-sse3 off: the processor taken to have no fisttp (§24.3, a control).
// --native-check IMAGE (CR12-A8, §17): every function of the image checked by its ISA's
// check (a64i's for arm64, x86i's decoder, the whitelist, the boundary set and the polls for amd64) without mapping or running
// it, on any host; one line a refused function, then the counts, status 0 when every function passed, 1 when not.
// --read-check [--lines] FILE... (§35.9): each form of the units, and forty edited copies of each, read straight and by the reader,
// the two held to each other; --lines, each line of a file a text of its own.
// --native-unlinked, first: the checks taken out, as in a program that does not link arbace/corecheck (a control: every native
// function refused, the evaluator running it).
// --native-two-slots off: the loader's rule of two slots in one register left out (coreflat.NativeTwoSlots, corecheck's twoSlots;
// a control: the share mutant's image run natively, its values judged by the road's own judge), no image sealed and no seal taken.
package main

import (
	"crypto/sha256"
	"fmt"
	"os"
	"path/filepath"
	"runtime"
	"runtime/debug"
	"strconv"
	"strings"
	"sync/atomic"
	"time"

	"arbace/ci"
	_ "arbace/cix86"     // functions of machine code run on x86i (queue 522c), as tools/cirun
	_ "arbace/corecheck" // the native images' checks: without them coreflat refuses every native function
	"arbace/coreflat"
	"arbace/crt"
)

func internal(format string, a ...any) {
	fmt.Fprintf(os.Stderr, "flatrun: internal: "+format+"\n", a...)
	os.Exit(70)
}

func main() {
	// Go's stack limit raised to Go's own ceiling (the review of cr12-depth-1222, finding 1; doc/core/BACKEND-PILOT.md §33): the
	// default, 1,000,000,000 bytes, lets a goroutine's stack reach only 512 MiB, since a stack doubles and 1 GiB is over it, and the
	// calls that run on Go's stack (the evaluator's, a native program's once a thread started, a setjmp's frame) need up to about
	// 1.8 KB a frame to coreflat.MaxDepth (1<<18). The runtime's ceiling is twice the default (maxstackceiling), so 1 GiB is usable.
	debug.SetMaxStack(2000000000)
	args := os.Args[1:]
	nodes, env, sigs, quiet := false, false, false, false
	native, report, census, checks := "", "", "", ""
	gcProbe := false
	if len(args) > 0 && args[0] == "--native-unlinked" {
		coreflat.CheckA64, coreflat.CheckX86, coreflat.Checker = nil, nil, ""
		args = args[1:]
	}
	// a mutant (reader-guard-1224): a binary image's table words not held to their parts, whose rows must then fail
	if len(args) > 1 && args[0] == "--native-bin-guard" {
		if args[1] != "off" {
			internal("--native-bin-guard: off")
		}
		coreflat.BinGuard = false
		args = args[2:]
	}
	// a control: the checks by another name (doc/core/BACKEND-PILOT.md §35)
	if len(args) > 1 && args[0] == "--native-checker" {
		coreflat.Checker = args[1]
		args = args[2:]
	}
	if (len(args) == 3 || len(args) == 4) && args[0] == "--native-seal" {
		seal(args[1], args[2], args[3:])
	}
	if len(args) == 3 && args[0] == "--native-of" {
		imageOf(args[1], args[2])
	}
	if len(args) == 2 && args[0] == "--native-text" {
		b, err := os.ReadFile(args[1])
		if err != nil {
			internal("%v", err)
		}
		if err := coreflat.BinText(b, os.Stdout); err != nil {
			internal("%v", err)
		}
		os.Exit(0)
	}
	// a control of the binary image's tables (emit-reloc-guard-1224): V written as a function's code offset, refused by its
	// column's name past a signed word
	if len(args) == 2 && args[0] == "--native-column" {
		v, err := strconv.Atoi(args[1])
		if err != nil {
			internal("--native-column: %q", args[1])
		}
		if err := coreflat.ColumnControl(v); err != nil {
			internal("%v", err)
		}
		os.Exit(0)
	}
	if len(args) == 2 && args[0] == "--native-check" {
		im, err := coreflat.OpenNative(args[1], true)
		if err != nil {
			internal("%v", err)
		}
		r := im.CheckAll()
		fmt.Print(r)
		if strings.Contains(r, "\trefused\t") {
			os.Exit(1)
		}
		os.Exit(0)
	}
	for len(args) > 0 && (args[0] == "--read-check" || args[0] == "--nodes" || args[0] == "--env" || args[0] == "--signals" || args[0] == "--quiet-faults" || args[0] == "--mutate" || args[0] == "--native" || args[0] == "--native-report" || args[0] == "--native-census" || args[0] == "--native-checks" || args[0] == "--native-ahead" || args[0] == "--native-windows" || args[0] == "--native-sse3" || args[0] == "--native-tls" ||
		args[0] == "--gc-probe" || args[0] == "--native-poll-budget" || args[0] == "--native-yield" || args[0] == "--native-yield-state" || args[0] == "--native-calls" || args[0] == "--native-nwide" || args[0] == "--native-wfree" || args[0] == "--native-arena" || args[0] == "--native-wlheap" || args[0] == "--native-stack-move" || args[0] == "--native-seal-asked" || args[0] == "--native-sealed-only" || args[0] == "--native-two-slots") {
		switch args[0] {
		case "--read-check":
			readCheck(args[1:])
		case "--gc-probe":
			gcProbe = true
		case "--native-poll-budget":
			if len(args) < 2 {
				internal("--native-poll-budget: no number")
			}
			n, err := strconv.ParseUint(args[1], 10, 64)
			if err != nil || n == 0 {
				internal("--native-poll-budget: %q", args[1])
			}
			coreflat.PollBudget = n
			args = args[1:]
		case "--native-yield":
			if len(args) < 2 || (args[1] != "return" && args[1] != "gosched") {
				internal("--native-yield: return or gosched")
			}
			coreflat.YieldGosched = args[1] == "gosched"
			args = args[1:]
		case "--native-calls":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal("--native-calls: on or off")
			}
			coreflat.NativeCalls = args[1] == "on"
			args = args[1:]
		case "--native-nwide":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal("--native-nwide: on or off")
			}
			coreflat.NativeNwide = args[1] == "on"
			args = args[1:]
		case "--native-arena":
			if len(args) < 2 || (args[1] != "mapped" && args[1] != "heap" && args[1] != "refused") {
				internal("--native-arena: mapped, heap or refused")
			}
			coreflat.NativeArena = args[1]
			if args[1] == "mapped" {
				coreflat.NativeArena = ""
			}
			args = args[1:]
		case "--native-wfree":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal("--native-wfree: on or off")
			}
			coreflat.NativeWfree = args[1] == "on"
			args = args[1:]
		case "--native-wlheap":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal("--native-wlheap: on or off")
			}
			coreflat.NativeWlHeap = args[1] == "on"
			args = args[1:]
		case "--native-ahead":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off" && args[1] != "unchecked") {
				internal("--native-ahead: on, off or unchecked")
			}
			coreflat.NativeAhead, coreflat.NativeAheadCheck = args[1] != "off", args[1] != "unchecked"
			args = args[1:]
		case "--native-windows":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off" && args[1] != "stale" && args[1] != "fresh") {
				internal("--native-windows: on, off, stale or fresh")
			}
			coreflat.NativeWindows, coreflat.NativeWindowsStale, coreflat.NativeWindowsKept = args[1] != "off", args[1] == "stale", args[1] != "fresh"
			args = args[1:]
		case "--native-yield-state":
			switch {
			case len(args) > 1 && args[1] == "on":
				coreflat.NativeYieldDrop = ""
			case len(args) > 1 && (args[1] == "gen" || args[1] == "ver" || args[1] == "sp" || args[1] == "top" || args[1] == "depth" || args[1] == "arena" || args[1] == "exits"):
				coreflat.NativeYieldDrop = args[1]
			default:
				internal("--native-yield-state: on, gen, ver, sp, top, depth, arena or exits")
			}
			args = args[1:]
		case "--native-sse3":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal("--native-sse3: on or off")
			}
			coreflat.NativeSSE3 = args[1] == "on"
			args = args[1:]
		case "--native-tls":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal("--native-tls: on or off")
			}
			coreflat.NativeTLS = args[1] == "on"
			args = args[1:]
		case "--native-stack-move":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal("--native-stack-move: on or off")
			}
			coreflat.NativeStackMove = args[1] == "on"
			args = args[1:]
		case "--native-two-slots":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal("--native-two-slots: on or off")
			}
			// (off: no image sealed and no seal taken, since the checks then are not the ones Checker names)
			coreflat.NativeTwoSlots = args[1] == "on"
			if !coreflat.NativeTwoSlots {
				coreflat.Checker = ""
			}
			args = args[1:]
		case "--native-seal-asked":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal("--native-seal-asked: on or off")
			}
			coreflat.NativeSealAsked = args[1] == "on"
			args = args[1:]
		case "--native-sealed-only":
			coreflat.NativeSealedOnly = true
		case "--nodes":
			nodes = true
		case "--env":
			env = true
		case "--signals": // a run a signal ended ends by it, as tools/cirun's
			sigs = true
		case "--quiet-faults":
			quiet = true
		case "--native", "--native-report", "--native-census", "--native-checks":
			if len(args) < 2 {
				internal("%s: no file", args[0])
			}
			switch args[0] {
			case "--native":
				native = args[1]
			case "--native-census":
				census = args[1]
			case "--native-checks":
				checks = args[1]
			default:
				report = args[1]
			}
			args = args[1:]
		default:
			if len(args) < 2 {
				internal("--mutate: no mutation")
			}
			coreflat.Mutate = args[1]
			args = args[1:]
		}
		args = args[1:]
	}
	if len(args) < 1 {
		internal("usage: flatrun [--nodes] [--env] [--mutate M] [--native IMAGE [--native-report FILE] [--native-census FILE] [--native-checks FILE] [--native-ahead on|off|unchecked] [--native-windows on|off|stale|fresh] [--native-tls on|off] [--native-sse3 on|off] [--native-poll-budget N] [--native-yield return|gosched] [--native-yield-state on|gen|sp|top|depth|arena] [--native-calls on|off] [--native-nwide on|off] [--native-wfree on|off] [--native-arena mapped|heap|refused] [--native-wlheap on|off] [--native-stack-move on|off] [--native-seal-asked on|off] [--native-sealed-only] [--native-two-slots on|off]] [--gc-probe] FILE [ARG...] | --native-check IMAGE | --native-seal TEXT-IMAGE BINARY-IMAGE [UNIT] | --native-of TEXT-IMAGE BINARY-IMAGE | --native-text BINARY-IMAGE | --read-check [--lines] FILE...")
	}
	text, err := os.ReadFile(args[0])
	if err != nil {
		internal("%v", err)
	}
	defer func() {
		if r := recover(); r != nil {
			internal("%v\n%s", r, debug.Stack())
		}
	}()
	m := crt.NewMem()
	// the streams themselves, no buffer, and the descriptors flatrun was started with, as tools/cirun (crt-spawn-1224)
	sys := crt.NewSys(m, os.Stdin, os.Stdout, os.Stderr)
	sys.Inherit()
	sys.StartWith()
	p := ci.NewProg(sys)
	if env {
		p.Env = os.Environ()
	}
	// the program run again as a child process (crt's spawn.go): this flatrun, its flags, the file's absolute path
	if exe, err := os.Executable(); err == nil {
		if r, err := filepath.EvalSymlinks(exe); err == nil {
			exe = r
		}
		file, _ := filepath.Abs(args[0])
		sys.SelfExe, sys.Argv0 = exe, "a.out"
		sys.Self = []string{exe}
		if nodes {
			sys.Self = append(sys.Self, "--nodes")
		}
		if env {
			sys.Self = append(sys.Self, "--env")
		}
		if sigs {
			sys.Self = append(sys.Self, "--signals", "--quiet-faults")
		}
		if coreflat.Mutate != "" {
			sys.Self = append(sys.Self, "--mutate", coreflat.Mutate)
		}
		if native != "" {
			img, _ := filepath.Abs(native)
			sys.Self = append(sys.Self, "--native", img)
		}
		sys.Self = append(sys.Self, file)
	}
	sys.StdFiles = [3]*os.File{os.Stdin, os.Stdout, os.Stderr}
	var start, entry *ci.Func
	if nodes {
		tops, err := ci.Parse(string(text))
		if err != nil {
			internal("%v", err)
		}
		l := ci.NewLoader(p)
		for _, t := range tops {
			l.Top(t)
		}
		start, entry = l.Start, l.Entry
	} else {
		if native != "" {
			im, err := coreflat.OpenNative(native, false)
			if err != nil {
				internal("%v", err)
			}
			im.Prepare()
			coreflat.Native = im
		}
		fl, err := coreflat.LoadText(p, string(text))
		if err != nil {
			internal("%v", err)
		}
		start, entry = fl.L.Start, fl.L.Entry
	}
	if entry == nil {
		internal("no entry")
	}
	argv := append([]string{"a.out"}, args[1:]...)
	var probeDone func()
	if gcProbe {
		probeDone = startGCProbe()
	}
	status, fault := p.RunMain(start, entry, argv)
	if probeDone != nil {
		probeDone()
	}
	if report != "" && coreflat.Native != nil {
		os.WriteFile(report, []byte(coreflat.Native.ReportText()), 0o644)
	}
	if census != "" && coreflat.Native != nil {
		os.WriteFile(census, []byte(coreflat.Native.CensusText()), 0o644)
	}
	if checks != "" && coreflat.Native != nil {
		os.WriteFile(checks, []byte(coreflat.Native.ChecksText()), 0o644)
	}
	if fault != nil && !quiet {
		fmt.Fprintln(os.Stderr, "flatrun: fault:", fault)
	}
	if sigs && p.Signal != 0 {
		crt.DieBy(p.Signal)
	}
	os.Exit(status)
}

// readCheck reads each file's forms straight and by the reader (coreflat.ReadCheck; doc/core/BACKEND-PILOT.md §35.9), and forty
// edited copies of each; with --lines, each line of a file is a text of its own, whatever it is, and only asked as it stands. It
// ends the program, 1 when one differs.
func readCheck(files []string) {
	lines := len(files) > 0 && files[0] == "--lines"
	if lines {
		files = files[1:]
	}
	st := 0
	for _, f := range files {
		b, err := os.ReadFile(f)
		if err != nil {
			internal("%v", err)
		}
		n, own, edited := 0, 0, 0
		if lines {
			for _, l := range strings.Split(strings.TrimSuffix(string(b), "\n"), "\n") {
				took, e := coreflat.ReadBoth(l)
				n++
				if took {
					own++
				}
				if e != nil && err == nil {
					err = e
				}
			}
		} else {
			n, own, edited, err = coreflat.ReadCheck(string(b), 40)
		}
		if err != nil {
			fmt.Printf("%s: %v\n", filepath.Base(f), err)
			st = 1
			continue
		}
		fmt.Printf("%s: %d forms, %d read straight, %d of the edited ones\n", filepath.Base(f), n, own, edited)
	}
	os.Exit(st)
}

// emitterOf is the key of the emitter of the text image text, of the file IMAGE.key that arbace.kernel.native writes beside it: a
// line, `arbace-native-key 1 EMITTER TEXT-SHA-256`; "" when there is none. One of another text is refused.
func emitterOf(image string, text []byte) string {
	b, err := os.ReadFile(image + ".key")
	if os.IsNotExist(err) {
		return ""
	}
	if err != nil {
		internal("%v", err)
	}
	var key, sum string
	if n, _ := fmt.Sscanf(string(b), "arbace-native-key 1 %s %s\n", &key, &sum); n != 2 || len(key) != 64 {
		internal("%s.key: not an emitter's key", image)
	}
	if sum != fmt.Sprintf("%x", sha256.Sum256(text)) {
		internal("%s.key: the emitter's key of another text", image)
	}
	return key
}

// imageOf asks that the binary image bin was made from the text image in, by the emitter of the key beside it
// (coreflat.ImageOf), and ends the program.
func imageOf(in, bin string) {
	text, err := os.ReadFile(in)
	if err != nil {
		internal("%v", err)
	}
	im, err := coreflat.OpenNative(bin, false)
	if err == nil {
		err = coreflat.ImageOf(im, text, emitterOf(in, text))
	}
	if err != nil {
		internal("%s: %v", bin, err)
	}
	os.Exit(0)
}

// seal makes the binary image out of the text image in, every function checked, each refused one told, sealed with the
// unit's text when one is given (coreflat.Seal; doc/core/BACKEND-PILOT.md §35), and ends the program. The file is written
// beside its place and renamed: an image a run has open is never written over. Its place may not be the text's or the unit's.
func seal(in, out string, unit []string) {
	if to, err := os.Stat(out); err == nil {
		for _, f := range append([]string{in}, unit...) {
			if st, err := os.Stat(f); err == nil && os.SameFile(st, to) {
				internal("%s: the binary image would replace what it is made from", out)
			}
		}
	}
	text, err := os.ReadFile(in)
	if err != nil {
		internal("%v", err)
	}
	utext := []byte{}
	if len(unit) > 0 {
		if utext, err = os.ReadFile(unit[0]); err != nil {
			internal("%v", err)
		}
	}
	p := ci.NewProg(crt.NewSys(crt.NewMem(), os.Stdin, os.Stdout, os.Stderr))
	b, report, err := coreflat.Seal(string(text), p, string(utext), emitterOf(in, text))
	if err != nil {
		internal("%s: %v", in, err)
	}
	f, err := os.CreateTemp(filepath.Dir(out), ".seal-*")
	if err != nil {
		internal("%v", err)
	}
	_, err = f.Write(b)
	if err == nil {
		err = f.Chmod(0o644)
	}
	if e := f.Close(); err == nil {
		err = e
	}
	if err == nil {
		err = os.Rename(f.Name(), out)
	}
	if err != nil {
		os.Remove(f.Name())
		internal("%v", err)
	}
	fmt.Print(report)
	os.Exit(0)
}

// startGCProbe starts CR12-P9's probe: a goroutine allocating and calling runtime.GC() every 20 ms, timing each, one ticking
// every millisecond, keeping its longest gap, and one stopping the world every 20 ms (runtime.Stack of every goroutine), keeping
// the longest stop; the function it returns stops them and writes the result on the standard error. The stop is the measure of
// native code that does not yield (queue 862): it waits for nothing else, while a collection waits for the cores its marking
// gets, and the ticker runs on beside native code that blocks a collection's marking alone.
func startGCProbe() func() {
	var stop atomic.Bool
	var gcs, gcMax, gcSum, gapMax, stops, stopMax atomic.Int64
	done := make(chan struct{}, 3)
	var sink []byte
	go func() {
		for !stop.Load() {
			sink = make([]byte, 1<<20)
			t := time.Now()
			runtime.GC()
			d := int64(time.Since(t))
			gcs.Add(1)
			gcSum.Add(d)
			if d > gcMax.Load() {
				gcMax.Store(d)
			}
			time.Sleep(20 * time.Millisecond)
		}
		_ = sink
		done <- struct{}{}
	}()
	go func() {
		last := time.Now()
		for !stop.Load() {
			time.Sleep(time.Millisecond)
			now := time.Now()
			if g := int64(now.Sub(last)); g > gapMax.Load() {
				gapMax.Store(g)
			}
			last = now
		}
		done <- struct{}{}
	}()
	go func() {
		buf := make([]byte, 1<<16)
		for !stop.Load() {
			time.Sleep(20 * time.Millisecond)
			t := time.Now()
			runtime.Stack(buf, true)
			stops.Add(1)
			if d := int64(time.Since(t)); d > stopMax.Load() {
				stopMax.Store(d)
			}
		}
		done <- struct{}{}
	}()
	t0 := time.Now()
	return func() {
		run := time.Since(t0)
		stop.Store(true)
		for range 3 {
			<-done
		}
		fmt.Fprintf(os.Stderr, "flatrun: gc-probe: run %.3f s; %d GCs, the longest %.3f s, in all %.3f s; a 1 ms ticker's longest gap %.3f s; %d stops of the world, the longest %.3f s\n",
			run.Seconds(), gcs.Load(), time.Duration(gcMax.Load()).Seconds(), time.Duration(gcSum.Load()).Seconds(), time.Duration(gapMax.Load()).Seconds(),
			stops.Load(), time.Duration(stopMax.Load()).Seconds())
	}
}
