package main

import (
	"fmt"
	"os"
	"runtime"
	"strconv"
	"strings"
	"time"

	"arbace/corebound"
	"arbace/corejs"
	"arbace/coreunits"
	"arbace/coreworlds"
	"arbace/js"
	"arbace/js/ir"
	"arbace/js/lower"
	"arbace/js/rt"
	"arbace/oi"
	"arbace/scm"
)

// trio is the program test/core/bound/trio.core opened (doc/core/SPEC.md §36.13): duo's Scheme and OCaml worlds and a third
// managed world, JavaScript's, on one agent of jsi's machine; C the flat world.
type trio struct {
	*duo
	t      *coreunits.Trio
	js     *coreworlds.JS
	ag     *rt.Agent
	coreJS bool
	jsUnit *rt.UnitCode
}

// swappedJS is the JavaScript world with the two arguments of its import ml_div in the other order: duo's swap-args, here.
type swappedJS struct{ *coreworlds.JS }

func (s swappedJS) Install(j *corebound.Join, im *corebound.Import) {
	if im.Name == "ml_div" {
		call := im.Call
		im.Call = func(a []any) any { return call([]any{a[1], a[0]}) }
	}
	s.JS.Install(j, im)
}

// openTrio opens the program at path, its flat world on CR3's evaluator (coreC) or on ci, and joins its worlds: the agent's depth
// limit CR8-J12's (40000 frames), its step limit wide (a run of the program, not of a test).
func openTrio(path string, coreC bool) (*trio, error) {
	raw, err := os.ReadFile(path)
	if err != nil {
		return nil, err
	}
	d := &duo{text: string(raw), root: rootOf(path), b: corebound.NewBoundary(), coreC: coreC}
	w, err := crossWorld(d.text, d.root, coreC, d.b)
	if err != nil {
		return nil, err
	}
	t := &trio{duo: d, t: coreunits.NewTrio(w)}
	d.s, d.o = coreworlds.NewScheme("scheme"), coreworlds.NewOCaml("ocaml")
	t.newJS()
	var j corebound.Managed = t.js
	if os.Getenv("CORE_BOUND_CONTROL") == "swap-args" {
		j = swappedJS{t.js}
	}
	d.j = t.t.Join(d.s, d.o, j)
	return t, nil
}

// newJS is the JavaScript world on an agent of its own.
func (t *trio) newJS() {
	t.ag = rt.NewAgent()
	t.ag.M.DepthLimit = 40000
	t.ag.M.StepLimit = 1 << 40
	r := rt.NewRealm(t.ag)
	t.ag.Realm = r
	t.js = coreworlds.NewJS("js", t.ag, r)
}

// initJS runs the JavaScript side's script, which defines functions only: its lowered unit (trio.core's) attached to jsi's
// machine by corejs (core), or its compiled package (the mode compiled), or jsi's IR on the machine alone (composed). Its status:
// 0, or the run's failure.
func (t *trio) initJS(core bool) int {
	side := t.root + "/" + attrOf(t.text, "js", ":side")
	src, err := os.ReadFile(side)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	attach := jsCompiled()
	if core && attach != nil {
		// the program run compiled (doc/core/SPEC.md §36.22, CR8-J16): managedc.js's package registered for jsi's unit in the place
		// of corejs's evaluator, its functions attached by NewUnitCode below
		attach()
	} else if core {
		cu, err := os.CreateTemp("", "trio-js-*.core")
		if err != nil {
			fmt.Fprintln(os.Stderr, "boundrun:", err)
			return 70
		}
		defer os.Remove(cu.Name())
		cu.WriteString(unitOf(t.text, ":js"))
		cu.Close()
		// corejs's line of what it registered, kept for the facts (not the program's stderr)
		lg, err := os.CreateTemp("", "trio-js-*.log")
		if err != nil {
			fmt.Fprintln(os.Stderr, "boundrun:", err)
			return 70
		}
		defer os.Remove(lg.Name())
		defer lg.Close()
		if err := corejs.Register(side, "script", cu.Name(), lg); err != nil {
			fmt.Fprintln(os.Stderr, "boundrun: refused:", err)
			return 3
		}
	}
	u, err := jsLower(string(src))
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	t.jsUnit = rt.NewUnitCode(u, string(src))
	t.coreJS = core && t.jsUnit.AOTAttached()
	leftElsewhere("js", core && attach != nil && t.coreJS)
	// the script's evaluation an entry into JavaScript (JS.Script): no call it makes drains the job queue
	var o rt.Outcome
	t.js.Script(func() { o = rt.ScriptEvaluation(t.ag, t.jsUnit) })
	if o.Abort != nil {
		t.js.Resume()
		fmt.Fprintln(os.Stderr, "boundrun: js aborted:", o.Abort.Reason)
		return 70
	}
	if o.Threw {
		fmt.Fprintln(os.Stderr, "boundrun: js threw at its script")
		return 2
	}
	// the machine's own controls (CORE_BOUND_CONTROL=js-static, js-dynamic; the review of mc-bound-js, M1): a second script, its one
	// function called, which no package compiled, run on jsi's machine: marked known at build (AOTKnown: interp-static) or made at
	// run time (interp-dynamic). The mode compiled counts the functions it ran there elsewhere (jsMachine), two, which the record
	// finds on js's count alone.
	if c := os.Getenv("CORE_BOUND_CONTROL"); core && (c == "js-static" || c == "js-dynamic") {
		text := "(function () { return 1; })();\n"
		u2, err := jsLower(text)
		if err != nil {
			fmt.Fprintln(os.Stderr, "boundrun:", err)
			return 70
		}
		uc := rt.NewUnitCode(u2, text)
		if c == "js-static" {
			uc.AOTKnown()
		}
		var o2 rt.Outcome
		t.js.Script(func() { o2 = rt.ScriptEvaluation(t.ag, uc) })
		if o2.Abort != nil || o2.Threw {
			fmt.Fprintln(os.Stderr, "boundrun: the control's script failed:", c)
			return 70
		}
	}
	return 0
}

// jsLower is jsi's IR of a script's source (sloppy unless its own directive says strict), as jsi lower makes it.
func jsLower(src string) (*ir.Unit, error) {
	prog, _, perr := js.Parse(src, js.Options{})
	if perr != nil {
		return nil, fmt.Errorf("%s: %s", perr.Ctor, perr.Msg)
	}
	return lower.Lower(src, prog, lower.Options{})
}

// runTrio runs the program trio, its status the program's: OCaml's unit initialized, JavaScript's script run, then Scheme's side,
// which calls js_main. MODE core: each side's lowered unit on its evaluator (JavaScript's attached to jsi's machine by corejs);
// composed: ci's nodes, si's evaluator, oi's compiler, jsi's machine.
func runTrio(path, mode, facts string, controls bool) int {
	core := mode == "core"
	if !core && mode != "composed" {
		fmt.Fprintln(os.Stderr, "boundrun trio: no mode", mode, "(core, composed)")
		return 2
	}
	ctl := os.Getenv("CORE_BOUND_CONTROL")
	compiles0 := scm.Compiles
	t, err := openTrio(path, core && ctl != "fallback-c")
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	d := t.duo
	switch ctl {
	case "pass-reentry":
		coreworlds.PassReentry = true
	case "pass-escape":
		coreworlds.PassEscape = true
	}
	if n, ok := strings.CutPrefix(ctl, "depth-"); ok {
		d.j.Max, _ = strconv.Atoi(n)
	}
	coreScheme := core && ctl != "fallback-scheme"
	d.b.Acquire("boundrun", "managed/baton")
	status := func() (st int) {
		defer func() {
			if r := recover(); r != nil {
				scm.FlushAll()
				if x, ok := r.(*oi.ExitSignal); ok {
					st = x.Code
					return
				}
				fmt.Fprintf(os.Stderr, "boundrun: internal failure: %v\n", r)
				st = 70
			}
		}()
		if st := d.initOCaml(core && ctl != "fallback-ocaml"); st != 0 {
			return st
		}
		if st := t.initJS(core && ctl != "fallback-js"); st != 0 {
			return st
		}
		return runSide(d.text, d.root, coreScheme, &d.siForms)
	}()
	if facts != "" {
		of := func(core bool, a, b string) string {
			if core {
				return a
			}
			return b
		}
		// what the core run left to a reference machine: duo's, and JavaScript's functions entered on jsi's machine (its unit
		// not attached, or a function of it run by the machine: AOTCounts)
		ac := t.ag.AOTCountsOf()
		jsMachine(ac.Static, ac.Dynamic)
		fb := 0
		if core {
			fb = scm.Compiles - compiles0 + ac.Static + ac.Dynamic
			if !d.coreOCaml {
				fb++
			}
			if !d.coreC {
				fb++
			}
			if !t.coreJS {
				fb++
			}
		}
		refused := strings.Join(d.b.Refused(), " ")
		if refused == "" {
			refused = "none"
		}
		os.WriteFile(facts, []byte(fmt.Sprintf("mode %s\nc %s\nscheme %s\nocaml %s\njs %s\nfallbacks %d\nsi-forms %d\nsi-compiles %d\njs-machine %d\nrefused %s\nhandles-live %d\nin-flight %d\nlocks-held %v\n",
			mode, of(d.coreC, "the flat unit on CR3's evaluator", "ci's node program"),
			of(coreScheme, "the lowered unit on CR7's evaluator", "si's evaluator"),
			of(d.coreOCaml, "the lowered unit on CR11's evaluator", "oi's compiler"),
			of(t.coreJS, "the lowered unit on corejs's evaluator", "jsi's machine"),
			fb, d.siForms, scm.Compiles-compiles0, ac.Static+ac.Dynamic, refused, d.b.Live(""), d.b.InFlight(), d.b.Held())), 0o644)
	}
	if controls && !t.controls() {
		return 1
	}
	return status
}

// dumpTrio writes the Scheme side's dump, as dumpDuo does, and jsi's IR print of the JavaScript side.
func dumpTrio(path, scmOut, jsOut string) bool {
	t, err := openTrio(path, false)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	return t.dump(scmOut, jsOut)
}

// dump writes the program's Scheme side's dump and its JavaScript side's IR.
func (t *trio) dump(scmOut, jsOut string) bool {
	if !writeDump(t.text, t.root, scmOut) {
		return false
	}
	src, err := os.ReadFile(t.root + "/" + attrOf(t.text, "js", ":side"))
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	u, err := jsLower(string(src))
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	if err := os.WriteFile(jsOut, []byte(ir.Print(u)), 0o644); err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	return true
}

// listListS64 is (list (list s64)), as the adapters name it.
var listListS64 = &corebound.Itype{K: "list", Text: "(list (list s64))", A: []*corebound.Itype{
	{K: "list", Text: "(list s64)", A: []*corebound.Itype{{K: "int", Text: "s64", Bits: 64, Signed: true}}}}}

// global is the JavaScript global name's value.
func (t *trio) global(name string) rt.Value {
	return rt.Get(t.ag, t.ag.Realm.Global, rt.KeyOf(name))
}

// jsCall calls the JavaScript function f on agent ag as boundrun's host does: its throw's text, or "" (a value), the panic another
// world carried through its frames raised again.
func (t *trio) jsCall(ag *rt.Agent, f rt.Value, args ...rt.Value) (res rt.Value, thrown string) {
	ab := rt.Protect(ag, func() { res = rt.Call(ag, f, rt.Undefined{}, args) })
	if ab != nil {
		t.js.Resume()
		panic(fmt.Sprintf("js aborted: %s", ab.Reason))
	}
	if ag.Abrupt() {
		v := ag.Catch()
		if o, ok := v.(rt.Object); ok {
			return nil, rt.ToString(ag, rt.Get(ag, o, rt.KeyOf("message"))).GoString()
		}
		return nil, rt.ToString(ag, v).GoString()
	}
	return res, ""
}

// controls runs the runtime's controls on the machines the program left, a line each.
func (t *trio) controls() bool {
	d := t.duo
	d.s.M = d.s.Main
	ok := true
	row := func(name string, good bool, detail string) {
		mark := "ok  "
		if !good {
			mark, ok = "FAIL", false
		}
		fmt.Printf("   %s control %s: %s\n", mark, name, detail)
	}
	// a cycle across JavaScript and OCaml (a JavaScript closure and an OCaml one that hold each other), reached by nothing:
	// collected
	gone := make(chan bool, 1)
	func() {
		v, _ := t.jsCall(t.ag, t.global("js_make_cycle"))
		f, isFn := v.(*rt.Function)
		if !isFn {
			row("cycle-collected", false, fmt.Sprintf("js_make_cycle gave %T", v))
			return
		}
		runtime.AddCleanup(f, func(int) { gone <- true }, 0)
	}()
	collected := false
	for i := 0; i < 20 && !collected; i++ {
		runtime.GC()
		select {
		case <-gone:
			collected = true
		case <-time.After(10 * time.Millisecond):
		}
	}
	row("cycle-collected", collected, "a JavaScript closure and an OCaml one that hold each other, unreachable: collected")
	// calls out of JavaScript without the managed worlds' lock: into OCaml by an import, of OCaml's function by its reference
	add5, _ := t.jsCall(t.ag, t.global("ml_adder"), float64(5))
	d.b.Release("boundrun", "managed/baton")
	const noBaton = "called without lock managed/baton held"
	// (the boundary's trap thrown in JavaScript as the boundary's error, CR8-J8)
	_, msg := t.jsCall(t.ag, t.global("ml_succ"), float64(1))
	row("no-baton-js", strings.Contains(msg, noBaton), "a call out of JavaScript into OCaml without it: "+msg)
	_, msg = t.jsCall(t.ag, add5, float64(1))
	row("no-baton-ref", strings.Contains(msg, noBaton), "a call of OCaml's function by its reference without it: "+msg)
	d.b.Acquire("boundrun", "managed/baton")
	// a call out of JavaScript by another agent (CR8-J11): refused before the call, a TypeError of the caller's; scm_bump, an
	// import with an effect (a count of Scheme's), not run, and the boundary's refusals as they were
	ag2 := rt.NewAgent()
	ag2.Realm = rt.NewRealm(ag2)
	bumps0, refused0 := d.scheme("scm_bumps"), strings.Join(d.b.Refused(), " ")
	_, msg = t.jsCall(ag2, t.global("scm_bump"), nil...)
	bumps1, refused1 := d.scheme("scm_bumps"), strings.Join(d.b.Refused(), " ")
	row("other-agent", strings.Contains(msg, "the boundary has one thread") && bumps1 == bumps0 && refused1 == refused0,
		fmt.Sprintf("a call of an import by another agent: %s; Scheme's count %v, then %v; refused kinds the same: %v", msg, bumps0, bumps1, refused1 == refused0))
	// a JavaScript array that is its own element, lifted at (list (list s64)): the trap, not a crash
	a := rt.CreateArrayFromList(t.ag, []rt.Value{})
	rt.DefinePropertyOrThrow(t.ag, a, rt.IndexKey(0), rt.DataDesc(a, true, true, true))
	tr := trapOf(func() { t.js.Lift("boundrun", listListS64, a) })
	row("cycle-lift", tr != nil && strings.Contains(tr.Error(), "holds itself"), fmt.Sprintf("a cyclic array lifted directly: %v", tr))
	// Scheme's exit inside a callback under JavaScript's frames (CR8-J10): carried through them as jsi's abort, raised again where
	// JavaScript was entered, so the exit is the program's with its code; the agent as it was after it: its depth and realm, and
	// the depth a recursion reaches before jsi's RangeError (js_depth) the same
	depth0, realm0 := t.ag.Depth, t.ag.Realm
	reach0, _ := t.jsCall(t.ag, t.global("js_depth"))
	code, other := func() (c int, other any) {
		defer func() {
			if r := recover(); r != nil {
				if x, isExit := r.(*scm.ExitPanic); isExit {
					c = x.Code
				} else {
					c, other = -1, r
				}
			}
		}()
		d.scheme("scm_exit_via_js")
		return -1, "no exit"
	}()
	if other != nil {
		row("exit-through-js", false, fmt.Sprintf("Scheme's (exit 7) under js_apply's frames: not the exit but %v", other))
	} else {
		sq, msg := t.jsCall(t.ag, t.global("js_square"), float64(3))
		reach1, _ := t.jsCall(t.ag, t.global("js_depth"))
		row("exit-through-js", code == 7 && sq == float64(9) && msg == "" && t.ag.Depth == depth0 && t.ag.Realm == realm0 && reach1 == reach0,
			fmt.Sprintf("Scheme's (exit 7) under js_apply's frames: the exit's code %d; js_square 3 after it: %v; the agent's depth %d, then %d; its realm the same: %v; js_depth %v, then %v",
				code, sq, depth0, t.ag.Depth, t.ag.Realm == realm0, reach0, reach1))
	}
	// a handle inside another type (§36.19), the third element's trap: no handle left live, none left lent. OCaml's own handles a
	// result made, then JavaScript's lower failing at the third (ml_cells_big), or the third no object of OCaml's (ml_cells_bad):
	// freed; Scheme's objects lent in a list, JavaScript's lower failing at the third (js_tallies_check): released; a list of
	// OCaml's handles lent back whose third was dropped (ml_cells_sum): the first two not lent after it, so they drop
	text := func(v any) string {
		if s, isStr := v.(*scm.String); isStr {
			return string(s.R)
		}
		return fmt.Sprint(v)
	}
	cell0 := d.b.Live("cell")
	_, big := t.jsCall(t.ag, t.global("ml_cells_big"), float64(3))
	cell1 := d.b.Live("cell")
	bad := text(d.scheme("scm_cells_bad"))
	cell2 := d.b.Live("cell")
	row("inner-own-unmade", strings.Contains(big, "no Number") && strings.Contains(bad, "its own object of cell") && cell1 == cell0 && cell2 == cell0,
		fmt.Sprintf("own handles made for a result, then the trap at the third (%s; %s): cells live %d, then %d and %d", big, bad, cell0, cell1, cell2))
	tally0 := d.b.Live("tally")
	chk := text(d.scheme("scm_check_tallies"))
	tally1 := d.b.Live("tally")
	row("inner-lend-released", strings.Contains(chk, "no Number") && tally1 == tally0,
		fmt.Sprintf("Scheme's objects lent in a list, the trap at the third (%s): tallies live %d, then %d", chk, tally0, tally1))
	cs, _ := t.jsCall(t.ag, t.global("ml_cells"), float64(3))
	arr, isArr := cs.(*rt.Array)
	if !isArr {
		row("inner-get-unlent", false, fmt.Sprintf("ml_cells gave %T", cs))
		return ok
	}
	c := func(i uint32) rt.Value { return rt.Get(t.ag, arr, rt.IndexKey(i)) }
	_, d2 := t.jsCall(t.ag, t.global("drop_cell"), c(2))
	_, sum := t.jsCall(t.ag, t.global("ml_cells_sum"), arr)
	_, d0 := t.jsCall(t.ag, t.global("drop_cell"), c(0))
	_, d1 := t.jsCall(t.ag, t.global("drop_cell"), c(1))
	cell3 := d.b.Live("cell")
	row("inner-get-unlent", d2 == "" && strings.Contains(sum, "used after it was freed") && d0 == "" && d1 == "" && cell3 == cell0,
		fmt.Sprintf("three cells lent back in a list, the third dropped first (%s): the first two drop after it (%q, %q); cells live %d, then %d", sum, d0, d1, cell0, cell3))
	return ok
}
