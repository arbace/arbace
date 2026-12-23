package main

import (
	"fmt"
	"os"
	"path/filepath"
	"strconv"
	"strings"

	"arbace/corebound"
	"arbace/coreunits"
	"arbace/corehs"
	"arbace/corepy"
	"arbace/coreworlds"
	"arbace/hs"
	"arbace/oi"
	"arbace/py"
	"arbace/scm"
)

// quintetRun is a run's options: the library's STG and its images, the facts' file, the runtime's controls.
type quintetRun struct {
	libs, image, facts string
	controls           bool
}

// quintet is the program test/core/bound/quintet.core opened (doc/core/SPEC.md §36.25): quartet's worlds and a fifth managed one,
// Haskell's, on hsi's machine; C the flat world.
type quintet struct {
	*quartet
	hs *coreworlds.Haskell
	m  *hs.Machine
	// hsAttached: the mode compiled's packages of the side's modules attached over corehs's registration (§36.34)
	hsAttached bool
}

// changed is the types ts, copies, with f done to each of kind k at any depth but in a function's.
func changed(ts []*corebound.Itype, k string, f func(*corebound.Itype)) []*corebound.Itype {
	var out []*corebound.Itype
	for _, t := range ts {
		c := *t
		c.A = changed(t.A, k, f)
		if t.K == k {
			f(&c)
		}
		out = append(out, &c)
	}
	return out
}

// wrongHs is the Haskell world told another signature of a function whose type has names in it (doc/core/SPEC.md §36.28), which it
// holds to the side's as it starts: hs-wrong-field, its import ml_mix's inner record with its fields in the other order;
// hs-wrong-case, its own hs_mix's enum with a case more.
type wrongHs struct {
	*coreworlds.Haskell
	what string
}

func (s wrongHs) Install(j *corebound.Join, im *corebound.Import) {
	if s.what == "hs-wrong-field" && im.Name == "ml_mix" {
		c := *im
		c.P = changed(im.P, "record", func(t *corebound.Itype) {
			if t.Names[0] == "x" {
				t.Names = []string{"y", "x"}
			}
		})
		im = &c
	}
	s.Haskell.Install(j, im)
}

func (s wrongHs) Expect(name string, p, r []*corebound.Itype) {
	if s.what == "hs-wrong-case" && name == "hs_mix" {
		p = changed(p, "enum", func(t *corebound.Itype) { t.Text = strings.Replace(t.Text, "blue", "blue pink", 1) })
	}
	s.Haskell.Expect(name, p, r)
}

// swappedHs is the Haskell world with the two arguments of its import ml_div in the other order: duo's swap-args, here.
type swappedHs struct{ *coreworlds.Haskell }

func (s swappedHs) Install(j *corebound.Join, im *corebound.Import) {
	if im.Name == "ml_div" {
		call := im.Call
		im.Call = func(a []any) any { return call([]any{a[1], a[0]}) }
	}
	s.Haskell.Install(j, im)
}

// quintetSide is the program openQuintet runs: its name (its Haskell units' prefix, NAME/MODULE), its Haskell module beside Bound
// and its boundary unit; quintet's, or a generated program's with a Haskell world (runBdiff, doc/core/SPEC.md §53.7).
var quintetSide = struct {
	name, module string
	unit         func(*corebound.World) joiner
}{"quintet", "Quintet", func(w *corebound.World) joiner { return coreunits.NewQuintet(w) }}

// openQuintet opens the program at path, its flat world on CR3's evaluator (coreC) or on ci, and joins its worlds: the limits
// quartet's, hsi's machine over the packages of o.libs and the side's STG, none of the side's modules loaded yet.
func openQuintet(path string, coreC bool, o quintetRun) (*quintet, error) {
	raw, err := os.ReadFile(path)
	if err != nil {
		return nil, err
	}
	d := &duo{text: string(raw), root: rootOf(path), b: corebound.NewBoundary(), coreC: coreC}
	w, err := crossWorld(d.text, d.root, coreC, d.b)
	if err != nil {
		return nil, err
	}
	q := &quintet{quartet: &quartet{trio: &trio{duo: d}}}
	d.s, d.o = coreworlds.NewScheme("scheme"), coreworlds.NewOCaml("ocaml")
	q.newJS()
	py.Configure("quintet", "")
	q.in = py.NewInterp(os.Stdout, os.Stderr)
	q.in.RecursionLimit = 20000
	q.py = coreworlds.NewPython("py", q.in)
	var libs []string
	if o.libs != "" {
		es, err := os.ReadDir(o.libs)
		if err != nil {
			return nil, err
		}
		for _, e := range es {
			if e.IsDir() {
				libs = append(libs, filepath.Join(o.libs, e.Name()))
			}
		}
	}
	q.m, err = hs.NewMachine(libs, d.root+"/"+attrOf(d.text, "hs", ":dump"), strings.NewReader(""), os.Stdout, os.Stderr)
	if err != nil {
		return nil, err
	}
	if o.image != "" {
		q.m.SetImageDir(o.image)
	}
	q.hs = coreworlds.NewHaskell("hs", q.m, "main:"+quintetSide.module, "main:Bound")
	var h corebound.Managed = q.hs
	switch ctl := os.Getenv("CORE_BOUND_CONTROL"); ctl {
	case "swap-args":
		h = swappedHs{q.hs}
	case "hs-wrong-field", "hs-wrong-case":
		h = wrongHs{q.hs, ctl}
	case "hs-lost-root":
		q.hs.Lost = "held"
	case "hs-lost-export":
		q.hs.Lost = "exports"
	}
	d.j = quintetSide.unit(w).Join(d.s, d.o, q.js, q.py, h)
	return q, nil
}

// unitNamed is the text of the program's unit whose :source is {... :unit "NAME"...}, "" without one.
func unitNamed(text, name string) string {
	for i, p := range strings.Split(text, "\n(core/unit ") {
		if i > 0 && strings.Contains(strings.SplitN(p, "\n", 2)[0], ":unit "+strconv.Quote(name)) {
			return "(core/unit " + strings.TrimSuffix(p, "\n") + "\n"
		}
	}
	return ""
}

// initHs starts the Haskell side, which runs none of its functions: its modules' closures on corehs's evaluator from their
// lowered units (core) or on hsi's interpreter (composed), the library's on hsi's in both. Its status: 0, or the run's failure.
func (q *quintet) initHs(core bool) (st int) {
	if core {
		for _, m := range []string{"Bound", quintetSide.module} {
			if err := corehs.Register("main:"+m, []byte(unitNamed(q.text, quintetSide.name+"/"+m))); err != nil {
				fmt.Fprintln(os.Stderr, "boundrun: refused:", err)
				return 3
			}
		}
	}
	// the program run compiled (doc/core/SPEC.md §36.34): each module's package registers its closures over corehs's, which keeps
	// those the compiler left (a closure refused, by name), so that what corehs's evaluator takes is counted elsewhere
	if attach := hsCompiled(); core && attach != nil {
		for _, a := range attach {
			a()
		}
		q.hsAttached = true
	}
	if os.Getenv("CORE_BOUND_CONTROL") == "hs-wrong-width" {
		s16 := []*corebound.Itype{{K: "int", Text: "s16", Bits: 16, Signed: true}}
		q.hs.Expect("hs_narrow", s16, s16)
	}
	if os.Getenv("CORE_BOUND_CONTROL") == "hs-recursive" {
		q.hs.Expect("hs_nest", []*corebound.Itype{s64}, []*corebound.Itype{s64})
	}
	defer func() {
		if r := recover(); r != nil {
			fmt.Fprintln(os.Stderr, "boundrun: hs refused at its start:", r)
			st = 2
		}
	}()
	q.hs.Start()
	return 0
}

// runQuintet runs the program quintet, its status the program's: OCaml's unit initialized, JavaScript's script and Python's module
// run, Haskell's side started, then Scheme's side, which calls hs_main and hs_finish. MODE core: each side's lowered unit on its
// evaluator; composed: ci's nodes, si's evaluator, oi's compiler, jsi's machine, pyi's loop, hsi's interpreter.
func runQuintet(path, mode string, o quintetRun) int {
	core := mode == "core"
	if !core && mode != "composed" {
		fmt.Fprintln(os.Stderr, "boundrun quintet: no mode", mode, "(core, composed)")
		return 2
	}
	ctl := os.Getenv("CORE_BOUND_CONTROL")
	compiles0 := scm.Compiles
	q, err := openQuintet(path, core && ctl != "fallback-c", o)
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
	coreHs := core && ctl != "fallback-hs"
	d.b.Acquire("boundrun", "managed/baton")
	var end any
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
					if q.hs.Ends(r) {
						end = r
						return
					}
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
		if st := q.initHs(coreHs); st != 0 {
			return st
		}
		return runSide(d.text, d.root, coreScheme, &d.siForms)
	}()
	if o.facts != "" {
		of := func(core bool, a, b string) string {
			if core {
				return a
			}
			return b
		}
		// what the core run left to a reference machine: quartet's, and the side's closures left to hsi's interpreter (corehs.Taken)
		ac := q.ag.AOTCountsOf()
		taken, left := corehs.Taken()
		jsMachine(ac.Static, ac.Dynamic)
		// the mode compiled: what corehs's evaluator took, what it left to hsi's interpreter and what hsi refused to install (a tree of
		// another shape) ran elsewhere than the side's packages (§36.34)
		hsOwn := hs.AOTInstalled - taken
		if compiledNow != nil {
			elsewhere["hs"] += taken + len(left) + hs.AOTRefused
		}
		fb := 0
		if core {
			fb = scm.Compiles - compiles0 + ac.Static + ac.Dynamic + int(corepy.Left()) + len(left)
			for _, on := range []bool{d.coreC, d.coreOCaml, q.coreJS, q.corePy, coreHs && (taken > 0 || q.hsAttached && hsOwn > 0)} {
				if !on {
					fb++
				}
			}
		}
		refused := strings.Join(d.b.Refused(), " ")
		if refused == "" {
			refused = "none"
		}
		os.WriteFile(o.facts, []byte(fmt.Sprintf("mode %s\nc %s\nscheme %s\nocaml %s\njs %s\npy %s\nhs %s\nhs-closures %d\nhs-left %q\nfallbacks %d\nrefused %s\nhandles-live %d\nin-flight %d\nlocks-held %v\n",
			mode, of(d.coreC, "the flat unit on CR3's evaluator", "ci's node program"),
			of(coreScheme, "the lowered unit on CR7's evaluator", "si's evaluator"),
			of(d.coreOCaml, "the lowered unit on CR11's evaluator", "oi's compiler"),
			of(q.coreJS, "the lowered unit on corejs's evaluator", "jsi's machine"),
			of(q.corePy, "the lowered unit on corepy's evaluator", "pyi's loop"),
			of(coreHs, "the lowered units on corehs's evaluator, the library on hsi", "hsi's interpreter"), taken, left,
			fb, refused, d.b.Live(""), d.b.InFlight(), d.b.Held())), 0o644)
	}
	if o.controls && !q.controls() {
		return 1
	}
	return q.hs.End(end, q.py.End(status))
}

// aotQuintet writes hsi's generator's Go of the Haskell side's modules (hs.GenAOT over the side's dump directory, every closure of
// each) into out, a directory a module: bound-build --compiled reads from it the shape each compiled closure is registered at, the
// tree's that hsi compiles the closure to (doc/core/SPEC.md §36.34). A closure hsi's generator refuses has no shape, and stays the
// evaluator's.
func aotQuintet(path, libs, out string) bool {
	q, err := openQuintet(path, false, quintetRun{libs: libs})
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	n, refused, err := q.m.GenAOT(q.root+"/"+attrOf(q.text, "hs", ":dump"), nil, out)
	for _, r := range refused {
		fmt.Println("refused\t" + r)
	}
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun quintet-aot:", err)
		return false
	}
	fmt.Printf("quintet-aot: %d closures, %d refused\n", n, len(refused))
	return true
}

// dumpQuintet writes the Scheme side's dump and jsi's IR print of the JavaScript side, as dumpTrio does; Python's is pyi's own
// (bin/pyi ir), Haskell's GHC's (bin/lib/core/bound-hs-stg).
func dumpQuintet(path, scmOut, jsOut string) bool {
	q, err := openQuintet(path, false, quintetRun{})
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	return q.dump(scmOut, jsOut)
}

// callHs calls the Haskell side's function name with args, as a call into the world: its value, or its error's text.
func (q *quintet) callHs(name string, args ...int64) (v any, err string) {
	as := make([]any, len(args))
	for i, a := range args {
		as[i] = q.hs.Lower("boundrun", s64, a)
	}
	v, t := q.hs.Call(nil, q.hs.Named("boundrun", name), as)
	if t != nil {
		return nil, t.Error()
	}
	return v, ""
}

var s64 = &corebound.Itype{K: "int", Text: "s64", Bits: 64, Signed: true}

// controls runs the runtime's controls on the machines the program left, a line each.
func (q *quintet) controls() bool {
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
	caught := func(f func()) (r any) {
		defer func() { r = recover() }()
		f()
		return nil
	}
	// the end that left a call into the Haskell function name of n: OCaml's exit code, Haskell's own (own), or neither (-1)
	exitOf := func(name string, n int64) (code int, own bool, other any) {
		switch x := caught(func() { q.callHs(name, n) }).(type) {
		case *oi.ExitSignal:
			return x.Code, false, nil
		case nil:
			return -1, false, "no end"
		default:
			return -1, q.hs.Ends(x), x
		}
	}
	var v any
	code, _, other := exitOf("hs_exit_via", 7)
	row("exit-through-hs", code == 7, fmt.Sprintf("OCaml's exit 7 under a handler of every exception: the exit's code %d (%v)", code, other))
	v, _ = q.callHs("hs_asynchronous")
	row("end-asynchronous", v != nil && q.hs.Lift("boundrun", s64, v) == any(int64(1)), fmt.Sprintf("that end in Haskell's handler, an asynchronous exception (1), an error (0): %v", q.hs.Lift("boundrun", s64, v)))
	code, _, other = exitOf("hs_exit_twice", 7)
	row("first-end", code == 7, fmt.Sprintf("OCaml's exit 7, then its exit 8 from the handler that caught it: the exit's code %d (%v)", code, other))
	code, _, other = exitOf("hs_exit_then_call", 7)
	row("end-kept", code == 7, fmt.Sprintf("OCaml's exit 7, its handler's call into OCaml and Haskell after it: the exit's code %d (%v)", code, other))
	code, _, other = exitOf("hs_exit_forked", 7)
	row("end-forked", code == 7, fmt.Sprintf("OCaml's exit 7 in a thread the call forked: the exit's code %d (%v)", code, other))
	code, _, other = exitOf("hs_exit_loop", 6)
	v, _ = q.callHs("hs_looped")
	row("end-forked-loop", code == 6 && q.hs.Lift("boundrun", s64, v) == any(int64(0)), fmt.Sprintf("OCaml's exit 6 in a forked thread, the call's own in a loop: the exit's code %d (%v), the loop run out: %v", code, other, q.hs.Lift("boundrun", s64, v)))
	_, own, _ := exitOf("hs_exit_success", 0)
	row("exit-success", own, fmt.Sprintf("exitSuccess out of a call: Haskell's end of the program %v", own))
	v, msg := q.callHs("hs_call_ml", 1)
	row("after-ends", msg == "" && v != nil && q.hs.Lift("boundrun", s64, v) == any(int64(2)), "a call after those ends, OCaml's ml_succ of 1 by Haskell: "+msg)
	d.b.Release("boundrun", "managed/baton")
	_, msg = q.callHs("hs_call_ml", 1)
	row("no-baton-hs", strings.Contains(msg, "called without lock managed/baton held"), "a call out of Haskell into OCaml without it: "+msg)
	d.b.Acquire("boundrun", "managed/baton")
	// a carrier with a thunk in it, which the edge's forcing never leaves: an internal failure, never a value
	r := caught(func() { q.hs.Lift("boundrun", s64, &hs.Thunk{L: &hs.Lambda{Name: "a control's"}}) })
	_, internal := r.(*corebound.Internal)
	row("not-forced", internal, fmt.Sprintf("a value not evaluated given to a lift: %v", r))
	// one object of Haskell's or two (T19): what holds something mutable is itself, in a box made again too, through two boxes too; two
	// values of two fields over one mutable object are two; an immutable value is no object, whatever it shares
	c1, _ := q.callHs("hs_new", 1)
	c2, _ := q.callHs("hs_new", 1)
	box := hs.Whnf(c1.(*hs.Held).V).(*hs.Con)
	of := func(f ...hs.Value) *hs.Con { return &hs.Con{DC: box.DC, F: f} }
	same := func(x, y hs.Value) bool { return q.hs.Same(&hs.Held{V: x}, &hs.Held{V: y}) }
	five, pair, loop, loop2 := of(int64(5)), of(box, int64(5)), of(int64(0)), of(int64(0))
	loop.F[0], loop2.F[0] = loop, loop2
	var bad []string
	for _, c := range []struct {
		what string
		one  bool
		x, y hs.Value
	}{{"itself", true, box, box}, {"its box again", true, box, of(box.F...)}, {"through two boxes", true, of(box), of(of(box.F...))},
		{"a pair with it", true, pair, pair}, {"two counters", false, box, c2.(*hs.Held).V}, {"two pairs with it", false, pair, of(box, int64(6))},
		{"a number's", false, five, five}, {"a double's", false, of(2.5), of(2.5)}, {"an empty one", false, of(), of()},
		{"a shared field's", false, of(five), of(five)}, {"one that holds itself", false, loop, loop}, {"two that do", false, loop, loop2}} {
		if same(c.x, c.y) != c.one {
			bad = append(bad, c.what)
		}
	}
	row("one-object", bad == nil, fmt.Sprintf("a counter one through its boxes made again, two of anything else; wrong: %q", bad))
	// carriers that the edge never makes, each refused by the lift: an enum's index out of its range, a result's third tag, a tuple of
	// another length; and OCaml's int that is no unit
	num := func(n int64) any { return q.hs.Lower("boundrun", s64, n) }
	list := func(n ...any) any { return q.hs.Lower("boundrun", &corebound.Itype{K: "list", Text: "(list s64)", A: []*corebound.Itype{s64}}, n) }
	two := []*corebound.Itype{s64, s64}
	enum := &corebound.Itype{K: "enum", Text: "(enum [a b])", Names: []string{"a", "b"}}
	bad = nil
	for _, c := range []struct {
		what string
		w    corebound.Managed
		t    *corebound.Itype
		v    any
	}{{"enum 2", q.hs, enum, num(2)}, {"enum -1", q.hs, enum, num(-1)}, {"result 2", q.hs, &corebound.Itype{K: "result", Text: "(result s64 s64)", A: two}, list(int64(2), int64(0))},
		{"tuple of 1", q.hs, &corebound.Itype{K: "tuple", Text: "(tuple [s64 s64])", A: two}, list(int64(1))},
		{"tuple of 3", q.hs, &corebound.Itype{K: "tuple", Text: "(tuple [s64 s64])", A: two}, list(int64(1), int64(2), int64(3))},
		{"OCaml's unit 1", q.o, &corebound.Itype{K: "tuple", Text: "(tuple [])"}, 1}} {
		r := caught(func() { c.w.Lift("boundrun", c.t, c.v) })
		if r == nil || !strings.Contains(fmt.Sprint(r), " is no "+c.t.Text) {
			bad = append(bad, fmt.Sprintf("%s: %v", c.what, r))
		}
	}
	row("carrier-shape", bad == nil, fmt.Sprintf("an index out of an enum's range, a tag, a length, an int for a unit: refused; not: %q", bad))
	// what another world holds and lets go: a resource of Haskell's by its object, a function by its reference
	q.callHs("hs_new", 1) // the export's own root, before the count
	live := q.m.HeldLive()
	func() {
		c, _ := q.callHs("hs_new", 1)
		h, isHeld := c.(*hs.Held)
		row("resource-held", isHeld && h.Res == "counter" && q.m.HeldLive() == live+1, fmt.Sprintf("a counter given out as a %T: one held value more", c))
	}()
	q.callHs("hs_make", 1) // the export's own root, before the count
	before := q.m.HeldLive()
	// a resource's end must be a function of the resource alone, giving nothing: hs_plus as the counter's is refused
	c, _ := q.callHs("hs_new", 1)
	r = caught(func() {
		e := d.j.Enter("bound.import drop_counter", q.py, q.hs)
		defer d.j.Leave(e)
		q.hs.Call(e, q.hs.Named("boundrun", "hs_plus"), []any{c})
	})
	row("end-type", r != nil && strings.Contains(fmt.Sprint(r), "end of counter is a (fn [(borrow \"counter\") s64] [s64])"), fmt.Sprintf("hs_plus as the counter's end: %v", r))
	func() {
		f, _ := q.callHs("hs_make", 1)
		held := q.hs.Lift("boundrun", &corebound.Itype{K: "fn", Text: "(fn [s64] [s64])", A: []*corebound.Itype{s64}, R: []*corebound.Itype{s64}}, f)
		row("held", q.m.HeldLive() == before+1, fmt.Sprintf("a function of Haskell's held by its reference %T: one held value more", held))
		_ = held.(*corebound.Ref).F
	}()
	row("let-go", q.m.HeldLive() == before, fmt.Sprintf("the reference dropped: %d held values, as before (%d)", q.m.HeldLive(), before))
	// a cycle through three worlds is Go's collector's, but for one hsi's weak pointer has a key in (CR8-H6)
	round := 0
	cycles := func(weak int64) int {
		q.callHs("hs_cycle", weak) // the export's own root, before the count
		n := q.m.HeldLive()
		for i := 0; i < 20; i++ {
			if v, msg := q.callHs("hs_cycle", weak); msg == "" && q.hs.Lift("boundrun", s64, v) == any(int64(119)) {
				round++ // called around the cycle until past 100: x + 118 for an x to 50, each via adding 1 at each of its two calls
			}
		}
		return q.m.HeldLive() - n
	}
	plain := cycles(0)
	good := plain < 5 && round == 20
	weak := cycles(1)
	row("cycle", good, fmt.Sprintf("20 cycles through Scheme and OCaml: %d held values left; with a weak pointer on each %d (the limit stated in CR8-H6)", plain, weak))
	_, msg = q.callHs("hs_give_box", 9)
	_, sent := q.callHs("hs_send_box", 9)
	row("own-of-another", strings.Contains(msg, "bound.import ml_new: a handle of another world's resource") && strings.Contains(sent, "an object of hs's own"),
		"OCaml's box declared Haskell's own, received and sent: "+msg+"; "+sent)
	// a constant that only an export reaches, through a collection of the machine's constants
	q.callHs("hs_tick", 1)
	again := q.m.CollectCAFs()
	v, msg = q.callHs("hs_tick", 1)
	row("export-state", again > 0 && msg == "" && q.hs.Lift("boundrun", s64, v) == any(int64(2)), fmt.Sprintf("a top-level IORef counted to 1, %d constants made anew, counted again: %v %s", again, q.hs.Lift("boundrun", s64, v), msg))
	// after the program's end: a call out is refused, a call in by name or by a function kept from before
	after, _ := q.m.ReplGlobal("main:Quintet/afterEnd")
	kept := q.hs.Named("boundrun", "hs_square")
	q.hs.End(nil, 0)
	x, _, raised := q.m.InCall(after)
	refused, isCon := hs.Whnf(x).(*hs.Con)
	row("after-end", !raised && isCon && strings.HasSuffix(refused.DC.Name, "/True"), fmt.Sprintf("a call out after the end, refused as such: %s", hs.ShowShallow(hs.Whnf(x))))
	_, t := q.hs.Call(nil, kept, []any{q.hs.Lower("boundrun", s64, int64(1))})
	r = caught(func() { q.hs.Named("boundrun", "hs_square") })
	row("after-end-in", t != nil && strings.Contains(t.Error(), "called after the program's end") && r != nil && strings.Contains(fmt.Sprint(r), "called after the program's end"),
		fmt.Sprintf("a call in after the end: %v; by name: %v", t, r))
	return ok
}
