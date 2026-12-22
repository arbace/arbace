// Command managedrun runs a unit of the core's managed and control dialects (doc/core/SPEC.md §18, §19; §19.8) on the core's
// evaluator, go/arbace/coremanaged over si's machine (go/arbace/scm), as si's light driver runs a program and si's AOT runs its
// compiled units. Usage: managedrun [--pp PSYNTAX.ss] [--lib DIR]... UNIT FILE [ARG...]: FILE is the program's name as
// (command-line) gives it; --pp is psyntax's text, booted when the unit needs psyntax (a late constant, a psyntax location),
// --lib its library path. The status is the program's (scm.Report's: 255 an uncaught raise, (exit n)'s n); a unit refused
// (by the evaluator, or a unit the dumper refused) "managedrun: refused: ..." with status 3, as si's AOT refuses; a trap of the
// dialects "managedrun: trap: ..." with status 72; managedrun's own failures "managedrun: internal: ..." with status 70.
// Every capture runs on the machine's heap frames (--one-shot heap, the default: 704-1 (b), the user 2026-12-18); --one-shot
// coro puts the tags whose captures are all :one on iter.Pull's coroutines, the compiled route's (SPEC.md §19.3), run here as
// its model and for its pool's checks (bin/core-kernel managed-sample).
//
// For managed-sample's rows and their negative controls (queue 735, CR7-OS3 (b)): MANAGEDRUN_MEASURE=1 defines the primitive
// probe-measure (tools/oneshot/gen-core.py's units) and redefines watchdog (tools/oneshot/gen.sps's measure, as the probe does),
// each writing the live Go heap after two collections to stderr as one line "M heap=... stack=... goroutines=... workers=..."
// (the coroutine workers made so far);
// MANAGEDRUN_CONTROL names one control's switch: force-overwrite (§19.5's rule broken), keep-used (a used :one continuation keeps
// its frames: the heap route's retention of 704-4, before 711), no-pool (a new coroutine a prompt), pool-share (a pooled
// worker's next region given the last region's coroutine), and queue 748's: drop-winds (a coroutine left by a panic leaves the
// resumer's wind list: its afters skipped), cross-ok (a :one continuation captured in a Go primitive's callback resumed) or
// kill-stop (a killed coroutine's worker stopped, the coroutines an abort passed through left suspended); and queue 779's
// leak-word (one word kept a heap resume: the retention rows' threshold must see it) and wind-up (si's wind exit restoring the
// list its entry recorded: a resumed copy's exit restores a stale one).
package main

import (
	"fmt"
	"os"
	"runtime"
	"runtime/debug"
	"runtime/pprof"

	"arbace/coremanaged"
	"arbace/scm"
)

// measure writes the live heap after two collections (the measure of managed-sample's retention rows).
func measure(a []any) any {
	scm.FlushAll()
	runtime.GC()
	runtime.GC()
	var ms runtime.MemStats
	runtime.ReadMemStats(&ms)
	fmt.Fprintf(os.Stderr, "M heap=%d stack=%d goroutines=%d workers=%d\n", ms.HeapAlloc, ms.StackInuse, runtime.NumGoroutine(),
		coremanaged.WorkersMade)
	return scm.Unspec
}

func main() {
	args := os.Args[1:]
	if os.Getenv("MANAGEDRUN_MEASURE") != "" {
		scm.Def("probe-measure", 0, 0, measure)
		scm.Def("watchdog", 1, 1, measure)
	}
	pp := ""
	var libs []string
	coro := false
	for len(args) > 1 && (args[0] == "--pp" || args[0] == "--lib" || args[0] == "--one-shot") {
		if args[0] == "--pp" {
			pp = args[1]
		} else if args[0] == "--one-shot" {
			if args[1] != "heap" && args[1] != "coro" {
				fmt.Fprintf(os.Stderr, "managedrun: internal: --one-shot heap or coro, not %s\n", args[1])
				os.Exit(70)
			}
			coro = args[1] == "coro"
		} else {
			libs = append(libs, args[1])
		}
		args = args[2:]
	}
	if len(args) < 2 {
		fmt.Fprintln(os.Stderr, "usage: managedrun [--pp PSYNTAX.ss] [--lib DIR]... [--one-shot heap|coro] UNIT FILE [ARG...]")
		os.Exit(70)
	}
	text, err := os.ReadFile(args[0])
	if err != nil {
		fmt.Fprintf(os.Stderr, "managedrun: internal: %v\n", err)
		os.Exit(70)
	}
	u, err := coremanaged.Load(string(text))
	if err != nil {
		fmt.Fprintf(os.Stderr, "managedrun: refused: %v\n", err)
		os.Exit(3)
	}
	if coro {
		u.CoroTags = u.OneShotTags
	}
	// a negative control's switch (bin/core-kernel managed-sample)
	switch c := os.Getenv("MANAGEDRUN_CONTROL"); c {
	case "":
	case "force-overwrite":
		coremanaged.ControlForceOverwrite = true
	case "keep-used":
		coremanaged.ControlKeepUsed = true
	case "no-pool":
		coremanaged.ControlNoPool = true
	case "pool-share":
		coremanaged.ControlPoolShare = true
	case "drop-winds":
		coremanaged.ControlDropWinds = true
	case "cross-ok":
		coremanaged.ControlCrossOK = true
	case "kill-stop":
		coremanaged.ControlKillStop = true
	case "leak-word":
		coremanaged.ControlLeakWord = true
	case "wind-up":
		scm.ControlWindUp = true
	default:
		fmt.Fprintf(os.Stderr, "managedrun: internal: MANAGEDRUN_CONTROL %s\n", c)
		os.Exit(70)
	}
	if r := coremanaged.Refused(u); r != "" {
		fmt.Fprintf(os.Stderr, "managedrun: refused: the dumper refused a unit: %s\n", r)
		os.Exit(3)
	}
	ppText := ""
	if u.NeedsPsyntax {
		b, err := os.ReadFile(pp)
		if err != nil {
			fmt.Fprintf(os.Stderr, "managedrun: internal: the unit needs psyntax: %v\n", err)
			os.Exit(70)
		}
		ppText = string(b)
	}
	if p := os.Getenv("SI_CPUPROFILE"); p != "" {
		if f, err := os.Create(p); err == nil {
			pprof.StartCPUProfile(f)
			scm.AtExit = pprof.StopCPUProfile
		}
	}
	defer func() {
		if r := recover(); r != nil {
			scm.FlushAll()
			if t, ok := r.(*coremanaged.Trap); ok {
				fmt.Fprintf(os.Stderr, "managedrun: trap: %s\n", t.Msg)
				os.Exit(72)
			}
			fmt.Fprintf(os.Stderr, "managedrun: internal: %v\n%s", r, debug.Stack())
			os.Exit(70)
		}
	}()
	os.Exit(coremanaged.Run(u, ppText, libs, args[1:]))
}
