package main

import (
	"fmt"
	"os"
	"strconv"
	"strings"
	"time"

	"arbace/corepy"
	"arbace/py"
	"arbace/scm"
)

// The mode compiled (doc/core/SPEC.md §36.22, CR8-C1 to CR8-C5): a program run as the core run is, but each managed side that has a
// target from its compiled package (bin/lib/core/bound-build --compiled, which writes the file naming them, compiled_sides.go), on
// the same machine: Scheme's unit run by its package's Main on si's machine, OCaml's code taken from its package (coreocaml.Compiled),
// Python's code objects attached by pyi to the IR text the package registered, JavaScript's functions attached by jsi to its unit
// (managedc.js's package registered by its Attach in the place of corejs's evaluator, mc-bound-js-1222); C's flat unit on CR3's.
// Each package counts its functions' first entries; the facts give them a side.

// compiledSide is a program's compiled sides: Scheme's entry, and the flags of the functions of Scheme's, OCaml's and JavaScript's
// packages; py whether Python's side was compiled; js the JavaScript package's Attach. A side the compiler refused (CR8-C4 (a)) has
// none of these and its reason in refused: bound-build leaves it to its evaluator, by name, and the facts count it so ("count SIDE
// refused").
type compiledSide struct {
	scheme                     func(*scm.M)
	schemeFns, ocamlFns, jsFns []bool
	py                         bool
	js                         func()
	// Haskell's side (quintet's, §36.34): a package a module, each its Attach and its Entered, in the order of the side's
	// modules; hsLeft the closures the compiler refused, "UNIT:MODULE NAME" each, left to corehs's evaluator by name
	hs      []func()
	hsFns   [][]bool
	hsLeft  []string
	refused map[string]string
}

var (
	// compiledSides is filled by compiled_sides.go, in the executable bound-build --compiled builds only
	compiledSides = map[string]*compiledSide{}
	// compiledNow is the program being run compiled, nil in the modes core and composed
	compiledNow *compiledSide
	// pyCodes is the Python side's code objects (its IR's), counted when it is read
	pyCodes int
	// elsewhere is, a side, what of it ran on another machine than its compiled package in the mode compiled (the review's F4): its
	// unit on its evaluator or reference machine (a refused side, skip-SIDE, a fallback) 1, and Scheme's forms si's compiler compiled
	elsewhere = map[string]int{}
)

// leftElsewhere counts side's unit run elsewhere when the program runs compiled and compiledHere is false.
func leftElsewhere(side string, compiledHere bool) {
	if compiledNow != nil && !compiledHere {
		elsewhere[side]++
	}
}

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

func ocamlCompiled() bool {
	return compiledNow != nil && compiledNow.refused["ocaml"] == "" && !skipCompiled("ocaml")
}
func pyCompiled() bool { return compiledNow != nil && compiledNow.py && !skipCompiled("py") }

// hsCompiled is the Haskell side's packages' Attach, a module each, when the program runs compiled, else nil.
func hsCompiled() []func() {
	if compiledNow == nil || compiledNow.refused["hs"] != "" || skipCompiled("hs") {
		return nil
	}
	return compiledNow.hs
}

// hsAll is the Haskell side's functions' flags, its modules' packages' in turn: one index a function of the side.
func (cs *compiledSide) hsAll() []bool {
	var all []bool
	for _, f := range cs.hsFns {
		all = append(all, f...)
	}
	return all
}

// jsCompiled is the JavaScript side's Attach when the program runs compiled, else nil.
func jsCompiled() func() {
	if compiledNow == nil || compiledNow.refused["js"] != "" || skipCompiled("js") {
		return nil
	}
	return compiledNow.js
}

// jsMachine counts, when the program runs compiled, the JavaScript functions jsi's machine ran (a function the compiler left, code
// made at run time: rt.AOTCounts) as elsewhere.
func jsMachine(static, dynamic int) {
	if compiledNow != nil {
		elsewhere["js"] += static + dynamic
	}
}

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

// missedOf is the indices of the functions not entered, a space between, "none" for none (the review of mc-bound-js, M2: the
// count's set, not its number alone, so that a package that marks another function's entry is found).
func missedOf(fns []bool) string {
	var b strings.Builder
	for i, e := range fns {
		if !e {
			if b.Len() > 0 {
				b.WriteByte(' ')
			}
			b.WriteString(strconv.Itoa(i))
		}
	}
	if b.Len() == 0 {
		return "none"
	}
	return b.String()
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
// to another machine: a unit run on its evaluator or reference machine 1, Scheme's forms si compiled, Python's entries left to pyi's
// loop, JavaScript's functions jsi's machine ran), "count SIDE 0 0 ELSEWHERE refused" for a side the compiler refused (left to its
// evaluator, its machine's line naming the reason).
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
	compiles0 := scm.Compiles
	st := run(path, "core", facts, controls)
	elsewhere["scheme"] += scm.Compiles - compiles0
	if facts != "" {
		raw, err := os.ReadFile(facts)
		if err == nil {
			t := string(raw)
			t = strings.Replace(t, "mode core\n", "mode compiled\n", 1)
			// side NAME: its machine's line (CORE the core run's text, the lowered unit on its evaluator) said compiled, and its count
			sideOf := func(name, core, compiled string, count func() string) {
				line := "\n" + name + " " + core + "\n"
				if why := cs.refused[name]; why != "" {
					t = strings.Replace(t, line, "\n"+name+" "+core+" (the compiler refused it: "+why+")\n", 1)
					t += fmt.Sprintf("count %s 0 0 %d refused\n", name, elsewhere[name])
					return
				}
				t = strings.Replace(t, line, "\n"+name+" "+compiled+"\n", 1)
				t += "count " + name + " " + count() + "\n"
				if fns, ok := map[string][]bool{"scheme": cs.schemeFns, "ocaml": cs.ocamlFns, "js": cs.jsFns, "hs": cs.hsAll()}[name]; ok {
					t += "missed " + name + " " + missedOf(fns) + "\n"
				}
			}
			side := func(name, evaluator, compiled string, count func() string) {
				sideOf(name, "the lowered unit on "+evaluator, compiled, count)
			}
			side("scheme", "CR7's evaluator", "the compiled unit on si's machine", func() string {
				return fmt.Sprintf("%d %d %d", ranOf(cs.schemeFns), len(cs.schemeFns), elsewhere["scheme"])
			})
			side("ocaml", "CR11's evaluator", "the compiled unit on oi's machine", func() string {
				return fmt.Sprintf("%d %d %d", ranOf(cs.ocamlFns), len(cs.ocamlFns), elsewhere["ocaml"])
			})
			if prog != "duo" {
				side("js", "corejs's evaluator", "the compiled unit on jsi's machine", func() string {
					return fmt.Sprintf("%d %d %d", ranOf(cs.jsFns), len(cs.jsFns), elsewhere["js"])
				})
			}
			// Python's side: quartet's, quintet's and bound-diff's generated programs' (bdiffUnits)
			if prog == "quartet" || prog == "quintet" || bdiffUnits[prog] != nil {
				side("py", "corepy's evaluator", "the compiled module on pyi's machine", func() string {
					return fmt.Sprintf("%d %d %d", corepy.Ran(), pyCodes, int(corepy.Left())+elsewhere["py"])
				})
			}
			// Haskell's (§36.34): its modules' closures compiled, the library's on hsi's interpreter as in the core run; ELSEWHERE what
			// corehs's evaluator took (a closure the compiler left, or the side skipped or refused), what hsi refused to install (another
			// tree's shape) and what corehs left to hsi's interpreter
			if prog == "quintet" {
				for _, l := range cs.hsLeft {
					t += "left hs " + l + "\n"
				}
				sideOf("hs", "the lowered units on corehs's evaluator, the library on hsi", "the compiled units on hsi's machine, the library on hsi", func() string {
					fns := cs.hsAll()
					return fmt.Sprintf("%d %d %d", ranOf(fns), len(fns), elsewhere["hs"])
				})
			}
			os.WriteFile(facts, []byte(t), 0o644)
		}
	}
	return st
}

// speedTurns is CORE_BOUND_SPEED's number of turns: with --controls, the speed's loops run in place of the controls (doc/core/SPEC.md
// §36.22, CR8-C8), after the program ran, on the machines it left.
func speedTurns() int {
	n, _ := strconv.Atoi(os.Getenv("CORE_BOUND_SPEED"))
	return n
}

// timed runs f turns times and prints a line: the loop's name, its turns, its crossings, the seconds.
func timed(name string, turns, crossings int, f func()) {
	t0 := time.Now()
	for i := 0; i < turns; i++ {
		f()
	}
	scm.FlushAll()
	fmt.Printf("speed %s turns %d crossings %d seconds %.3f\n", name, turns, turns*crossings, time.Since(t0).Seconds())
}

// speed is duo's loop: Scheme's scm_even and OCaml's ml_odd calling each other, 1,000 crossings a turn.
func (d *duo) speed(turns int) bool {
	d.s.M = d.s.Main
	timed("scheme-ocaml", turns, 1000, func() { d.scheme("scm_even", int64(1000)) })
	return true
}

// speed is quartet's loops: Python's py_down and Scheme's scm_down calling each other (1,000 crossings a turn); the import c_twice
// called as Python's built-in, into C, which calls Python's py_inc twice (3 crossings a turn).
func (q *quartet) speed(turns int) bool {
	q.duo.s.M = q.duo.s.Main
	timed("python-scheme", turns, 1000, func() {
		if _, err := q.call("py_down", py.NewInt(1000)); err != "" {
			panic(err)
		}
	})
	c := q.py.Named("boundrun", "c_twice")
	timed("python-c", turns*1000, 3, func() {
		if _, t := q.py.Call(nil, c, []any{py.NewInt(5)}); t != nil {
			panic(t.Error())
		}
	})
	return true
}
