// Command managedrun runs a unit of the core's managed and control dialects (doc/core/SPEC.md §18, §19; §19.8) on the core's
// evaluator, go/arbace/coremanaged over si's machine (go/arbace/scm), as si's light driver runs a program and si's AOT runs its
// compiled units. Usage: managedrun [--pp PSYNTAX.ss] [--lib DIR]... UNIT FILE [ARG...]: FILE is the program's name as
// (command-line) gives it; --pp is psyntax's text, booted when the unit needs psyntax (a late constant, a psyntax location),
// --lib its library path. The status is the program's (scm.Report's: 255 an uncaught raise, (exit n)'s n); a unit refused
// (by the evaluator, or a unit the dumper refused) "managedrun: refused: ..." with status 3, as si's AOT refuses; a trap of the
// dialects "managedrun: trap: ..." with status 72; managedrun's own failures "managedrun: internal: ..." with status 70.
// --one-shot heap runs every capture on the machine's heap frames (the one-shot route off: its tags' prompts too), the route
// the evaluator takes for :multi tags; the default puts the tags whose captures are all :one on iter.Pull's coroutines.
package main

import (
	"fmt"
	"os"
	"runtime/debug"
	"runtime/pprof"

	"arbace/coremanaged"
	"arbace/scm"
)

func main() {
	args := os.Args[1:]
	pp := ""
	var libs []string
	heap := false
	for len(args) > 1 && (args[0] == "--pp" || args[0] == "--lib" || args[0] == "--one-shot") {
		if args[0] == "--pp" {
			pp = args[1]
		} else if args[0] == "--one-shot" {
			heap = args[1] == "heap"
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
	if heap {
		u.CoroTags = nil
	}
	// a negative control's switch (bin/core-kernel managed-sample): §19.5's rule broken
	if os.Getenv("MANAGEDRUN_CONTROL") == "force-overwrite" {
		coremanaged.ControlForceOverwrite = true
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
