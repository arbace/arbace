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
// --native-wlheap off: a frame's wide area made as before item 390, on Go's stack when small (coreflat.NativeWlHeap, §23.8,
// native-wlstack's control). --native-stack-move on: the goroutine's stack moved after each step (coreflat.NativeStackMove,
// item 390's stress). --native-ahead off: a function checked at its own first entry from Go alone, every first call of it a step
// (CR12-P44 (a), the comparison), unchecked: its callees' native entries asked for without their checks (a control);
// --native-checks FILE writes the checks made in order (§25). --native-windows off: the four windows' slabs fixed (the stack, the
// data, the heap, the read-only data), every access to another mapping a step (the comparison), stale: a window kept when its
// slab was unmapped (a control). --native-tls off: every thread's native code reads the main thread's thread-local objects
// (coreflat.NativeTLS, §26, llvm-tls's control). --native-sse3 off: the processor taken to have no fisttp (§24.3, a control).
// --native-check IMAGE (CR12-A8, §17): every function of the image checked by its ISA's
// check (a64i's for arm64, x86i's decoder, the whitelist, the boundary set and the polls for amd64) without mapping or running
// it, on any host; one line a refused function, then the counts, status 0 when every function passed, 1 when not.
// --native-unlinked, first: the checks taken out, as in a program that does not link arbace/corecheck (a control: every native
// function refused, the evaluator running it).
package main

import (
	"bufio"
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

func internal(out *bufio.Writer, format string, a ...any) {
	if out != nil {
		out.Flush()
	}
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
	nodes, env := false, false
	native, report, census, checks := "", "", "", ""
	gcProbe := false
	if len(args) > 0 && args[0] == "--native-unlinked" {
		coreflat.CheckA64, coreflat.CheckX86 = nil, nil
		args = args[1:]
	}
	if len(args) == 2 && args[0] == "--native-check" {
		itext, err := os.ReadFile(args[1])
		if err != nil {
			internal(nil, "%v", err)
		}
		im, err := coreflat.ParseNative(string(itext))
		if err != nil {
			internal(nil, "%v", err)
		}
		r := im.CheckAll()
		fmt.Print(r)
		if strings.Contains(r, "\trefused\t") {
			os.Exit(1)
		}
		os.Exit(0)
	}
	for len(args) > 0 && (args[0] == "--nodes" || args[0] == "--env" || args[0] == "--mutate" || args[0] == "--native" || args[0] == "--native-report" || args[0] == "--native-census" || args[0] == "--native-checks" || args[0] == "--native-ahead" || args[0] == "--native-windows" || args[0] == "--native-sse3" || args[0] == "--native-tls" ||
		args[0] == "--gc-probe" || args[0] == "--native-poll-budget" || args[0] == "--native-yield" || args[0] == "--native-calls" || args[0] == "--native-nwide" || args[0] == "--native-wfree" || args[0] == "--native-wlheap" || args[0] == "--native-stack-move") {
		switch args[0] {
		case "--gc-probe":
			gcProbe = true
		case "--native-poll-budget":
			if len(args) < 2 {
				internal(nil, "--native-poll-budget: no number")
			}
			n, err := strconv.ParseUint(args[1], 10, 64)
			if err != nil || n == 0 {
				internal(nil, "--native-poll-budget: %q", args[1])
			}
			coreflat.PollBudget = n
			args = args[1:]
		case "--native-yield":
			if len(args) < 2 || (args[1] != "return" && args[1] != "gosched") {
				internal(nil, "--native-yield: return or gosched")
			}
			coreflat.YieldGosched = args[1] == "gosched"
			args = args[1:]
		case "--native-calls":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal(nil, "--native-calls: on or off")
			}
			coreflat.NativeCalls = args[1] == "on"
			args = args[1:]
		case "--native-nwide":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal(nil, "--native-nwide: on or off")
			}
			coreflat.NativeNwide = args[1] == "on"
			args = args[1:]
		case "--native-wfree":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal(nil, "--native-wfree: on or off")
			}
			coreflat.NativeWfree = args[1] == "on"
			args = args[1:]
		case "--native-wlheap":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal(nil, "--native-wlheap: on or off")
			}
			coreflat.NativeWlHeap = args[1] == "on"
			args = args[1:]
		case "--native-ahead":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off" && args[1] != "unchecked") {
				internal(nil, "--native-ahead: on, off or unchecked")
			}
			coreflat.NativeAhead, coreflat.NativeAheadCheck = args[1] != "off", args[1] != "unchecked"
			args = args[1:]
		case "--native-windows":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off" && args[1] != "stale") {
				internal(nil, "--native-windows: on, off or stale")
			}
			coreflat.NativeWindows, coreflat.NativeWindowsStale = args[1] != "off", args[1] == "stale"
			args = args[1:]
		case "--native-sse3":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal(nil, "--native-sse3: on or off")
			}
			coreflat.NativeSSE3 = args[1] == "on"
			args = args[1:]
		case "--native-tls":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal(nil, "--native-tls: on or off")
			}
			coreflat.NativeTLS = args[1] == "on"
			args = args[1:]
		case "--native-stack-move":
			if len(args) < 2 || (args[1] != "on" && args[1] != "off") {
				internal(nil, "--native-stack-move: on or off")
			}
			coreflat.NativeStackMove = args[1] == "on"
			args = args[1:]
		case "--nodes":
			nodes = true
		case "--env":
			env = true
		case "--native", "--native-report", "--native-census", "--native-checks":
			if len(args) < 2 {
				internal(nil, "%s: no file", args[0])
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
				internal(nil, "--mutate: no mutation")
			}
			coreflat.Mutate = args[1]
			args = args[1:]
		}
		args = args[1:]
	}
	if len(args) < 1 {
		internal(nil, "usage: flatrun [--nodes] [--env] [--mutate M] [--native IMAGE [--native-report FILE] [--native-census FILE] [--native-checks FILE] [--native-ahead on|off|unchecked] [--native-windows on|off|stale] [--native-tls on|off] [--native-sse3 on|off] [--native-poll-budget N] [--native-yield return|gosched] [--native-calls on|off] [--native-nwide on|off] [--native-wfree on|off] [--native-wlheap on|off] [--native-stack-move on|off]] [--gc-probe] FILE [ARG...]")
	}
	text, err := os.ReadFile(args[0])
	if err != nil {
		internal(nil, "%v", err)
	}
	out := bufio.NewWriterSize(os.Stdout, 1<<16)
	defer func() {
		if r := recover(); r != nil {
			internal(out, "%v\n%s", r, debug.Stack())
		}
	}()
	m := crt.NewMem()
	sys := crt.NewSys(m, os.Stdin, out, os.Stderr)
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
			internal(out, "%v", err)
		}
		l := ci.NewLoader(p)
		for _, t := range tops {
			l.Top(t)
		}
		start, entry = l.Start, l.Entry
	} else {
		if native != "" {
			itext, err := os.ReadFile(native)
			if err != nil {
				internal(out, "%v", err)
			}
			im, err := coreflat.ParseNative(string(itext))
			if err != nil {
				internal(out, "%v", err)
			}
			im.Prepare()
			coreflat.Native = im
		}
		fl, err := coreflat.LoadText(p, string(text))
		if err != nil {
			internal(out, "%v", err)
		}
		start, entry = fl.L.Start, fl.L.Entry
	}
	if entry == nil {
		internal(out, "no entry")
	}
	argv := append([]string{"a.out"}, args[1:]...)
	var probeDone func()
	if gcProbe {
		probeDone = startGCProbe()
	}
	status, fault := p.RunMain(start, entry, argv)
	out.Flush()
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
	if fault != nil {
		fmt.Fprintln(os.Stderr, "flatrun: fault:", fault)
	}
	os.Exit(status)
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
