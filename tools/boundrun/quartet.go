package main

import (
	"fmt"
	"os"
	"reflect"
	"runtime"
	"strconv"
	"strings"
	"time"

	"arbace/corebound"
	"arbace/corepy"
	"arbace/coreunits"
	"arbace/coreworlds"
	"arbace/oi"
	"arbace/py"
	"arbace/scm"
)

// quartet is the program test/core/bound/quartet.core opened (doc/core/SPEC.md §36.16): trio's worlds and a fourth managed one,
// Python's, on one interpreter of pyi's machine; C the flat world.
type quartet struct {
	*trio
	q      *coreunits.Quartet
	py     *coreworlds.Python
	in     *py.Interp
	corePy bool
}

// swappedPy is the Python world with the two arguments of its import ml_div in the other order: duo's swap-args, here.
type swappedPy struct{ *coreworlds.Python }

func (s swappedPy) Install(j *corebound.Join, im *corebound.Import) {
	if im.Name == "ml_div" {
		call := im.Call
		im.Call = func(a []any) any { return call([]any{a[1], a[0]}) }
	}
	s.Python.Install(j, im)
}

// openQuartet opens the program at path, its flat world on CR3's evaluator (coreC) or on ci, and joins its worlds: the agent's
// limits trio's, the interpreter's recursion limit CR8-P13's (20000 frames; CORE_BOUND_CONTROL=py-recursion: Python's 1000).
func openQuartet(path string, coreC bool) (*quartet, error) {
	raw, err := os.ReadFile(path)
	if err != nil {
		return nil, err
	}
	d := &duo{text: string(raw), root: rootOf(path), b: corebound.NewBoundary(), coreC: coreC}
	w, err := crossWorld(d.text, d.root, coreC, d.b)
	if err != nil {
		return nil, err
	}
	q := &quartet{trio: &trio{duo: d}, q: coreunits.NewQuartet(w)}
	d.s, d.o = coreworlds.NewScheme("scheme"), coreworlds.NewOCaml("ocaml")
	q.newJS()
	ctl := os.Getenv("CORE_BOUND_CONTROL")
	py.Configure("quartet", "")
	q.in = py.NewInterp(os.Stdout, os.Stderr)
	if ctl != "py-recursion" {
		q.in.RecursionLimit = 20000
	}
	q.py = coreworlds.NewPython("py", q.in)
	var p corebound.Managed = q.py
	if ctl == "swap-args" {
		p = swappedPy{q.py}
	}
	d.j = q.q.Join(d.s, d.o, q.js, p)
	return q, nil
}

// initPy runs the Python side's module, which defines functions only: its code objects on corepy's evaluator from its lowered unit
// (core) or on pyi's loop (composed). Its status: 0, or the run's failure.
func (q *quartet) initPy(core bool) int {
	ir, err := os.ReadFile(q.root + "/" + attrOf(q.text, "py", ":dump"))
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	if core && !pyCompiled() {
		if err := corepy.Register(string(ir), []byte(unitOf(q.text, ":python")), "quartet"); err != nil {
			fmt.Fprintln(os.Stderr, "boundrun: refused:", err)
			return 3
		}
	}
	code, err := py.ReadIR(string(ir))
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	q.corePy = core && code.Native != nil
	// elsewhere unless the compiled module's natives are what pyi attached (G2: natives not attached, the module on pyi's loop)
	leftElsewhere("py", q.corePy && pyCompiled())
	pyCodes = codesOf(code)
	if t := q.py.Load(code, "quartet"); t != nil {
		fmt.Fprintln(os.Stderr, "boundrun: py raised at its module:", t)
		return 2
	}
	return 0
}

// runQuartet runs the program quartet, its status the program's: OCaml's unit initialized, JavaScript's script and Python's module
// run, then Scheme's side, which calls py_main. MODE core: each side's lowered unit on its evaluator; composed: ci's nodes, si's
// evaluator, oi's compiler, jsi's machine, pyi's loop.
func runQuartet(path, mode, facts string, controls bool) int {
	core := mode == "core"
	if !core && mode != "composed" {
		fmt.Fprintln(os.Stderr, "boundrun quartet: no mode", mode, "(core, composed)")
		return 2
	}
	ctl := os.Getenv("CORE_BOUND_CONTROL")
	compiles0 := scm.Compiles
	q, err := openQuartet(path, core && ctl != "fallback-c")
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	d := q.duo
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
				switch x := r.(type) {
				case *oi.ExitSignal:
					st = x.Code
				case *coreworlds.PyExit:
					st = x.Code()
				default:
					fmt.Fprintf(os.Stderr, "boundrun: internal failure: %v\n", r)
					st = 70
				}
			}
		}()
		if st := d.initOCaml(core && ctl != "fallback-ocaml"); st != 0 {
			return st
		}
		if st := q.initJS(core && ctl != "fallback-js"); st != 0 {
			return st
		}
		if st := q.initPy(core && ctl != "fallback-py"); st != 0 {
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
		// what the core run left to a reference machine: trio's, and Python's code objects, instructions and frames left to pyi's
		// loop (corepy.Left)
		ac := q.ag.AOTCountsOf()
		jsMachine(ac.Static, ac.Dynamic)
		fb := 0
		if core {
			fb = scm.Compiles - compiles0 + ac.Static + ac.Dynamic + int(corepy.Left())
			for _, on := range []bool{d.coreC, d.coreOCaml, q.coreJS, q.corePy} {
				if !on {
					fb++
				}
			}
		}
		refused := strings.Join(d.b.Refused(), " ")
		if refused == "" {
			refused = "none"
		}
		os.WriteFile(facts, []byte(fmt.Sprintf("mode %s\nc %s\nscheme %s\nocaml %s\njs %s\npy %s\nfallbacks %d\nrefused %s\nhandles-live %d\nin-flight %d\nlocks-held %v\n",
			mode, of(d.coreC, "the flat unit on CR3's evaluator", "ci's node program"),
			of(coreScheme, "the lowered unit on CR7's evaluator", "si's evaluator"),
			of(d.coreOCaml, "the lowered unit on CR11's evaluator", "oi's compiler"),
			of(q.coreJS, "the lowered unit on corejs's evaluator", "jsi's machine"),
			of(q.corePy, "the lowered unit on corepy's evaluator", "pyi's loop"),
			fb, refused, d.b.Live(""), d.b.InFlight(), d.b.Held())), 0o644)
	}
	if controls && !q.controls() {
		return 1
	}
	return q.py.End(status)
}

// dumpQuartet writes the Scheme side's dump and jsi's IR print of the JavaScript side, as dumpTrio does; Python's is pyi's own
// (bin/pyi ir).
func dumpQuartet(path, scmOut, jsOut string) bool {
	q, err := openQuartet(path, false)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	return q.dump(scmOut, jsOut)
}

// state is the interpreter's main thread as pyi holds it: its current frame, the exception handled, its depths (the recursion's, the
// C level's, the direct calls'), the levels it was resumed from and the containers being written.
func (q *quartet) state() string {
	t := reflect.ValueOf(q.in.Main).Elem()
	s := fmt.Sprintf("frame %x handled %x", t.FieldByName("Frame").Pointer(), t.FieldByName("Handled").Elem().Pointer())
	for _, f := range []string{"depth", "cdepth", "direct"} {
		s += fmt.Sprintf(" %s %d", f, t.FieldByName(f).Int())
	}
	for _, f := range []string{"outer", "repring"} {
		s += fmt.Sprintf(" %s %d", f, t.FieldByName(f).Len())
	}
	return s
}

// call calls the Python side's function name with args, as a call into the world: its value, or what left it.
func (q *quartet) call(name string, args ...any) (v any, err string) {
	v, t := q.py.Call(nil, q.py.Named("boundrun", name), args)
	if t != nil {
		return nil, t.Error()
	}
	return v, ""
}

// controls runs the runtime's controls on the machines the program left, a line each.
func (q *quartet) controls() bool {
	if n := speedTurns(); n > 0 {
		return q.speed(n)
	}
	d := q.duo
	d.s.M = d.s.Main
	ok := true
	row := func(name string, good bool, detail string) {
		mark := "ok  "
		if !good {
			mark, ok = "FAIL", false
		}
		scm.FlushAll()
		fmt.Printf("   %s control %s: %s\n", mark, name, detail)
	}
	// whether the Python function made by mk is collected once only the worlds' own edges hold it; keep runs on it first
	watched := func(mk string, keep func(any)) bool {
		gone := make(chan bool, 1)
		func() {
			v, _ := q.call(mk)
			f, isFn := v.(*py.Function)
			if !isFn {
				return
			}
			keep(f)
			runtime.AddCleanup(f, func(int) { gone <- true }, 0)
		}()
		q.call("py_square", py.NewInt(1)) // a frame of pyi's reused may hold the last value
		for i := 0; i < 20; i++ {
			runtime.GC()
			select {
			case <-gone:
				return true
			case <-time.After(10 * time.Millisecond):
			}
		}
		return false
	}
	row("cycle-collected", watched("py_make_cycle", func(any) {}), "a Python closure and a Scheme one that hold each other, unreachable: collected")
	held := watched("py_make_held", func(any) {})
	row("cycle-held", !held && d.b.Live("holder") == 1, fmt.Sprintf("a cycle through an own handle: collected %v, %d holder live before its drop", held, d.b.Live("holder")))
	for _, h := range d.b.Handles("holder") {
		d.b.Drop("boundrun", h, "holder")
	}
	row("cycle-dropped", watched("py_make_held", func(f any) { q.call("py_drop_held", f) }) && d.b.Live("") == 0,
		"the same, its handle dropped by Python: collected, no handle live")
	// a call out by another thread of Python's, no call of another world's above it: refused, nothing armed
	_, msg := q.call("py_thread")
	row("other-thread", msg == "" && d.b.InFlight() == 0, fmt.Sprintf("the row above: refused in that thread; %d calls in flight %s", d.b.InFlight(), msg))
	// calls out of Python without the managed worlds' lock: into OCaml by an import, of OCaml's function by its reference
	add5, _ := q.call("py_adder", py.NewInt(5))
	d.b.Release("boundrun", "managed/baton")
	const noBaton = "called without lock managed/baton held"
	_, msg = q.call("py_call_py", py.NewInt(1))
	row("no-baton-py", strings.Contains(msg, noBaton), "a call out of Python into OCaml without it: "+msg)
	_, msg = q.call("py_apply", add5, py.NewInt(1))
	row("no-baton-ref", strings.Contains(msg, noBaton), "a call of OCaml's function by its reference without it: "+msg)
	d.b.Acquire("boundrun", "managed/baton")
	// OCaml's exit under Python's frames (CR8-P10): their finally runs, a handler that catches it is overruled, the exit OCaml's
	before := q.state()
	// what ended a call into Python's function name of x
	endOf := func(name string, x any) (end any) {
		defer func() { end = recover() }()
		q.call(name, x)
		return nil
	}
	exitOf := func(name string) (c int, other any) {
		defer func() {
			if r := recover(); r != nil {
				if x, isExit := r.(*oi.ExitSignal); isExit {
					c = x.Code
				} else {
					c, other = -1, r
				}
			}
		}()
		q.call(name, py.NewInt(7))
		return -1, "no exit"
	}
	code, other := exitOf("py_exit_via")
	after := q.state()
	row("exit-through-py", code == 7 && other == nil && before == after, fmt.Sprintf("OCaml's exit 7 under py_exit_via's frames: the exit's code %d (%v); the thread's state before it (%s) after it (%s)", code, other, before, after))
	// two ends under one call into Python: the program ends as the first says
	code, other = exitOf("py_exit_twice")
	row("first-end", code == 7 && other == nil, fmt.Sprintf("OCaml's exit 7, then its exit 8 from the handler that caught it: the exit's code %d (%v)", code, other))
	// the end kept while Python's handler of it calls out and back in
	code, other = exitOf("py_exit_then_call")
	row("end-kept", code == 7 && other == nil, fmt.Sprintf("OCaml's exit 7, its handler's call into OCaml and Python after it: the exit's code %d (%v)", code, other))
	// Python's own end: its status and its text pyi's (py.ExitStatus), the text by the program's sys.stderr
	ends := ""
	for _, x := range []any{py.NewStr("bye"), py.NewInt(-1), py.NewInt(1<<32 + 5), py.None} {
		if e, isPy := endOf("py_exit_with", x).(*coreworlds.PyExit); isPy {
			ends += fmt.Sprintf("%d ", e.Code())
		}
		said, _ := q.call("py_said")
		if s, isStr := said.(*py.Str); isStr {
			ends += fmt.Sprintf("%q ", s.String())
		}
	}
	row("exit-status", ends == `1 "bye\n" -1 "" 5 "" 0 "" `, "sys.exit of 'bye', -1, 2**32 + 5 and None: "+ends)
	// bound is the main interpreter's module (CR8-P12)
	sub, _ := q.call("py_sub")
	said := ""
	if s, isStr := sub.(*py.Str); isStr {
		said = s.String()
	}
	row("subinterpreter", said == "ImportError: bound is the main interpreter's module: the boundary has one thread", "import bound in a subinterpreter: "+said)
	// the same of an error that leaves a call into Python
	before = q.state()
	_, msg = q.call("py_inc", py.NewInt(-1))
	after = q.state()
	row("error-out-of-py", msg == "py: ValueError: negative -1" && before == after, fmt.Sprintf("%s; the thread's state before it (%s) after it (%s)", msg, before, after))
	// a handle inside another type (CR8-T18), the third element's trap: no handle left live, none left lent. Python's own cups made
	// for JavaScript's result, the third a box's handle (py_cups_bad_row): freed; OCaml's boxes lent back by Python in a list, the
	// third dropped first (py_boxes_row): the first two not lent after it, so they drop
	text := func(v any) string {
		if s, isStr := v.(*py.Str); isStr {
			return s.String()
		}
		return fmt.Sprint(v)
	}
	cup0, box0 := d.b.Live("cup"), d.b.Live("box")
	bad, _ := q.call("py_cups_bad_row")
	cup1 := d.b.Live("cup")
	lent, _ := q.call("py_boxes_row")
	box1 := d.b.Live("box")
	row("py-inner-unmade", strings.Contains(text(bad), "its own object of cup") && cup1 == cup0 && strings.Contains(text(lent), "used after it was freed") && box1 == box0,
		fmt.Sprintf("Python's cups made for a result, the trap at the third (%s): cups live %d, then %d; OCaml's boxes lent back, the third dropped (%s): boxes live %d, then %d",
			text(bad), cup0, cup1, text(lent), box0, box1))
	// after the program's end (CR8-P9): a function of atexit's calls out
	q.call("py_at_end")
	late, _ := q.py.Named("boundrun", "late").(*py.List)
	q.py.End(0)
	said = "nothing"
	if late != nil && len(late.Items) == 1 {
		if s, isStr := late.Items[0].(*py.Str); isStr {
			said = s.String()
		}
	}
	row("after-end", strings.Contains(said, "called after the program's end"), "a call out by a function of atexit's: "+said)
	return ok
}
