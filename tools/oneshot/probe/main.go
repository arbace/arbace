// Queue 704's probes (tools/oneshot/oneshot.sh): managedrun (tools/managedrun) and si's light driver (test/scheme/si-driver)
// in one command, with a measure where the program asks for it (core units: the primitive probe-measure; si's programs:
// (watchdog N), redefined here) and at the end (scm.AtExit, before coremanaged.Run releases the coroutines still suspended):
// the Go heap after two collections, the stacks, the RSS, the goroutines, the collections, the bytes and objects allocated
// so far, on stderr as one line "M key=value ...". PROBE_HEAPPROF=P writes a heap profile P.NUMGC at each measure.
//
//	probe core [--one-shot heap|coro] [--pp PSYNTAX.ss] [--lib DIR]... UNIT [ARG...]
//	probe si --pp PSYNTAX.ss [--lib DIR]... FILE
//
// The evaluator's route is the heap's (managedrun's default since queue 735); --one-shot coro runs the tags whose captures are
// all :one on iter.Pull's coroutines (the compiled route's model).
//
// A core unit lowered from Scheme (bin/core-kernel scheme's lowering of si's --aot-dump: gen.sps on the core, queue 711) boots
// psyntax from --pp; its (watchdog N) is the measure as in si's programs. PROBE_CONTROL=keep-used sets
// coremanaged.ControlKeepUsed (a used :one continuation keeps its frames, the heap route's retention before 711: the
// retention check's negative control); PROBE_CONTROL=no-pool sets coremanaged.ControlNoPool (a new Go coroutine a prompt, as
// before 711: the pool's measure) and pool-share coremanaged.ControlPoolShare (the pool's negative control).
package main

import (
	"fmt"
	"os"
	"runtime"
	"runtime/pprof"
	"strings"

	"arbace/coremanaged"
	"arbace/scm"
)

func rssKB() int64 {
	b, _ := os.ReadFile("/proc/self/status")
	for _, l := range strings.Split(string(b), "\n") {
		if strings.HasPrefix(l, "VmRSS:") {
			var n int64
			fmt.Sscanf(strings.TrimSpace(l[6:]), "%d", &n)
			return n
		}
	}
	return 0
}

func measure() {
	scm.FlushAll()
	runtime.GC()
	runtime.GC()
	var ms runtime.MemStats
	runtime.ReadMemStats(&ms)
	if p := os.Getenv("PROBE_HEAPPROF"); p != "" {
		if f, err := os.Create(fmt.Sprintf("%s.%d", p, ms.NumGC)); err == nil {
			pprof.WriteHeapProfile(f)
			f.Close()
		}
	}
	fmt.Fprintf(os.Stderr, "M heap=%d stack=%d sys=%d rss=%d goroutines=%d numgc=%d totalalloc=%d mallocs=%d\n",
		ms.HeapAlloc, ms.StackInuse, ms.Sys, rssKB()*1024, runtime.NumGoroutine(), ms.NumGC, ms.TotalAlloc, ms.Mallocs)
}

func main() {
	args := os.Args[1:]
	scm.Def("probe-measure", 0, 0, func(a []any) any { measure(); return scm.Unspec })
	if len(args) > 0 && args[0] == "core" {
		args = args[1:]
		coro := false
		pp := ""
		var libs []string
		for len(args) > 1 && (args[0] == "--one-shot" || args[0] == "--pp" || args[0] == "--lib") {
			switch args[0] {
			case "--one-shot":
				coro = args[1] == "coro"
			case "--pp":
				pp = args[1]
			default:
				libs = append(libs, args[1])
			}
			args = args[2:]
		}
		scm.Def("watchdog", 1, 1, func(a []any) any { measure(); return scm.Unspec })
		switch os.Getenv("PROBE_CONTROL") {
		case "keep-used":
			coremanaged.ControlKeepUsed = true
		case "no-pool":
			coremanaged.ControlNoPool = true
		case "pool-share":
			coremanaged.ControlPoolShare = true
		}
		text, err := os.ReadFile(args[0])
		if err != nil {
			panic(err)
		}
		u, err := coremanaged.Load(string(text))
		if err != nil {
			fmt.Fprintf(os.Stderr, "probe: refused: %v\n", err)
			os.Exit(3)
		}
		if coro {
			u.CoroTags = u.OneShotTags
		}
		scm.AtExit = measure
		defer func() {
			if r := recover(); r != nil {
				scm.FlushAll()
				fmt.Fprintf(os.Stderr, "probe: %v\n", r)
				os.Exit(72)
			}
		}()
		ppText := ""
		if u.NeedsPsyntax {
			b, err := os.ReadFile(pp)
			if err != nil {
				panic(err)
			}
			ppText = string(b)
		}
		os.Exit(coremanaged.Run(u, ppText, libs, args[1:]))
	}
	if len(args) > 0 && args[0] == "si" {
		args = args[1:]
		pp := ""
		var libs []string
		for len(args) > 1 && (args[0] == "--pp" || args[0] == "--lib") {
			if args[0] == "--pp" {
				pp = args[1]
			} else {
				libs = append(libs, args[1])
			}
			args = args[2:]
		}
		scm.CommandLine = args
		// (watchdog N) is the measure in si's programs ((psyntax system $all)'s list is psyntax's boot's, so no new name)
		scm.Def("watchdog", 1, 1, func(a []any) any { measure(); return scm.Unspec })
		scm.GCTune()
		ppb, err := os.ReadFile(pp)
		if err != nil {
			panic(err)
		}
		src, err := os.ReadFile(args[0])
		if err != nil {
			panic(err)
		}
		m := scm.NewM()
		status := scm.Report(func() {
			m.Boot(scm.ReadAllString(string(ppb)))
			m.SetLibraryPath(libs)
			forms, _ := scm.ReadProgram(string(src))
			m.RunProgram(forms)
		})
		measure()
		os.Exit(status)
	}
	fmt.Fprintln(os.Stderr, "usage: probe core [--one-shot heap|coro] [--pp PP] [--lib DIR]... UNIT [ARG...] | probe si --pp PP [--lib DIR]... FILE")
	os.Exit(2)
}
