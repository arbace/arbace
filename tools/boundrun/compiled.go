package main

import (
	"fmt"
	"os"
	"strings"

	"arbace/corepy"
	"arbace/py"
	"arbace/scm"
)

// The mode compiled (doc/core/SPEC.md §36.22, CR8-C1 to CR8-C5): a program run as the core run is, but each managed side that has a
// target from its compiled package (bin/lib/core/bound-build --compiled, which writes the file naming them, compiled_sides.go), on
// the same machine: Scheme's unit run by its package's Main on si's machine, OCaml's code taken from its package (coreocaml.Compiled),
// Python's code objects attached by pyi to the IR text the package registered. JavaScript's side has no target yet (mc-js-1222) and
// stays on corejs's evaluator; C's flat unit on CR3's. Each package counts its functions' first entries; the facts give them a side.

// compiledSide is a program's compiled sides: Scheme's entry, and the flags of the functions of Scheme's and OCaml's packages; py
// whether Python's side was compiled (bound-build leaves a module the compiler refuses to the evaluator, named).
type compiledSide struct {
	scheme              func(*scm.M)
	schemeFns, ocamlFns []bool
	py                  bool
}

var (
	// compiledSides is filled by compiled_sides.go, in the executable bound-build --compiled builds only
	compiledSides = map[string]*compiledSide{}
	// compiledNow is the program being run compiled, nil in the modes core and composed
	compiledNow *compiledSide
	// pyCodes is the Python side's code objects (its IR's), counted when it is read
	pyCodes int
)

// skipCompiled is the count's own control (CORE_BOUND_CONTROL=skip-SIDE): the side's compiled package silently not entered, its
// unit run on its evaluator in its place, the facts as if it had been.
func skipCompiled(side string) bool { return os.Getenv("CORE_BOUND_CONTROL") == "skip-"+side }

// schemeCompiled is the Scheme side's compiled entry when the program runs compiled, else nil.
func schemeCompiled() func(*scm.M) {
	if compiledNow == nil || skipCompiled("scheme") {
		return nil
	}
	return compiledNow.scheme
}

func ocamlCompiled() bool { return compiledNow != nil && !skipCompiled("ocaml") }
func pyCompiled() bool    { return compiledNow != nil && compiledNow.py && !skipCompiled("py") }

// codesOf is c's code objects: c, then its constants' code objects, in preorder (corepy's countCodes).
func codesOf(c *py.Code) int {
	n := 1
	for _, k := range c.Consts {
		if co, ok := k.(*py.CodeObject); ok {
			n += codesOf(co.Code)
		}
	}
	return n
}

func ranOf(fns []bool) int {
	n := 0
	for _, e := range fns {
		if e {
			n++
		}
	}
	return n
}

// runProgram runs prog by run in mode; compiled is the core run with the compiled sides, its facts rewritten to say so and given the
// counts: a line a side, "count SIDE RAN TOTAL ELSEWHERE" (the functions that ran compiled, those the unit has, the entries left
// to another machine: Python's to pyi's loop), "count js -" (no target).
func runProgram(prog, path, mode, facts string, controls bool, run func(path, mode, facts string, controls bool) int) int {
	if mode != "compiled" {
		return run(path, mode, facts, controls)
	}
	cs := compiledSides[prog]
	if cs == nil {
		fmt.Fprintf(os.Stderr, "boundrun %s: no compiled sides (an executable of bin/core-kernel bound-build --compiled runs the mode compiled)\n", prog)
		return 2
	}
	compiledNow = cs
	st := run(path, "core", facts, controls)
	if facts != "" {
		raw, err := os.ReadFile(facts)
		if err == nil {
			t := string(raw)
			t = strings.Replace(t, "mode core\n", "mode compiled\n", 1)
			t = strings.Replace(t, "\nscheme the lowered unit on CR7's evaluator\n", "\nscheme the compiled unit on si's machine\n", 1)
			t = strings.Replace(t, "\nocaml the lowered unit on CR11's evaluator\n", "\nocaml the compiled unit on oi's machine\n", 1)
			t = strings.Replace(t, "\npy the lowered unit on corepy's evaluator\n", "\npy the compiled module on pyi's machine\n", 1)
			t = strings.Replace(t, "\njs the lowered unit on corejs's evaluator\n", "\njs the lowered unit on corejs's evaluator (no target yet: mc-js-1222)\n", 1)
			t += fmt.Sprintf("count scheme %d %d 0\ncount ocaml %d %d 0\n", ranOf(cs.schemeFns), len(cs.schemeFns), ranOf(cs.ocamlFns), len(cs.ocamlFns))
			if prog != "duo" {
				t += "count js -\n"
			}
			if prog == "quartet" {
				t += fmt.Sprintf("count py %d %d %d\n", corepy.Ran(), pyCodes, corepy.Left())
			}
			os.WriteFile(facts, []byte(t), 0o644)
		}
	}
	return st
}
