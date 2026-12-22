package main

import (
	"fmt"
	"os"
	"runtime"
	"strconv"
	"strings"
	"time"

	"arbace/corebound"
	"arbace/coreocaml"
	"arbace/coreworlds"
	"arbace/oi"
	"arbace/scm"
)

// duo is the program test/core/bound/duo.core opened: its boundary, its flat world, its two managed worlds joined.
type duo struct {
	text, root string
	b          *corebound.Boundary
	x          *corebound.Duo
	j          *corebound.Join
	s          *coreworlds.Scheme
	o          *coreworlds.OCaml
	coreC      bool
	coreOCaml  bool
	siForms    int
}

// openDuo opens the program at path, its flat world on CR3's evaluator (coreC) or on ci, and joins its worlds.
func openDuo(path string, coreC bool) (*duo, error) {
	raw, err := os.ReadFile(path)
	if err != nil {
		return nil, err
	}
	d := &duo{text: string(raw), root: rootOf(path), b: corebound.NewBoundary(), coreC: coreC}
	w, err := crossWorld(d.text, d.root, coreC, d.b)
	if err != nil {
		return nil, err
	}
	d.x = corebound.NewDuo(w)
	d.s, d.o = coreworlds.NewScheme("scheme"), coreworlds.NewOCaml("ocaml")
	d.j = d.x.Join(d.s, d.o)
	return d, nil
}

// initOCaml runs the OCaml side's initialization, which registers its functions: its lowered unit on CR11's evaluator (core) or
// its Lambda on oi's compiler.
func (d *duo) initOCaml(core bool) (st int) {
	d.coreOCaml = core
	src, err := os.ReadFile(d.root + "/" + attrOf(d.text, "ocaml", ":dump"))
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	p := oi.NewProgram([]string{"duo"})
	u, err := oi.ParseUnit(src)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
	var code *oi.Code
	if core {
		code, err = coreocaml.Load(p, u, []byte(unitOf(d.text, ":ocaml")))
	} else {
		code, err = p.Compile(u)
	}
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun: refused:", err)
		return 3
	}
	d.o.Th = oi.NewThread()
	defer func() {
		if r := recover(); r != nil {
			ex, ok := r.(*oi.Exn)
			if !ok {
				panic(r)
			}
			fmt.Fprintf(os.Stderr, "Fatal error: exception %s\n", oi.FormatException(ex.V))
			st = 2
		}
	}()
	p.RunInit(d.o.Th, code)
	return 0
}

// runDuo runs the program duo (doc/core/SPEC.md §36.9), its status the program's: OCaml's unit initialized, then Scheme's side
// run. MODE core: each side's lowered unit on its evaluator; composed: ci's nodes, si's evaluator, oi's compiler.
func runDuo(path, mode, facts string, controls bool) int {
	core := mode == "core"
	if !core && mode != "composed" {
		fmt.Fprintln(os.Stderr, "boundrun duo: no mode", mode, "(core, composed)")
		return 2
	}
	ctl := os.Getenv("CORE_BOUND_CONTROL")
	compiles0 := scm.Compiles
	d, err := openDuo(path, core && ctl != "fallback-c")
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return 70
	}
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
		return runSide(d.text, d.root, coreScheme, &d.siForms)
	}()
	if facts != "" {
		of := func(core bool, a, b string) string {
			if core {
				return a
			}
			return b
		}
		// what the core run left to a reference machine: the forms si's compiler compiled, OCaml's unit compiled by oi, the
		// flat world on ci's nodes
		fb := 0
		if core {
			fb = scm.Compiles - compiles0
			if !d.coreOCaml {
				fb++
			}
			if !d.coreC {
				fb++
			}
		}
		refused := strings.Join(d.b.Refused(), " ")
		if refused == "" {
			refused = "none"
		}
		os.WriteFile(facts, []byte(fmt.Sprintf("mode %s\nc %s\nscheme %s\nocaml %s\nfallbacks %d\nsi-forms %d\nsi-compiles %d\nrefused %s\nhandles-live %d\nlocks-held %v\n",
			mode, of(d.coreC, "the flat unit on CR3's evaluator", "ci's node program"),
			of(coreScheme, "the lowered unit on CR7's evaluator", "si's evaluator"),
			of(d.coreOCaml, "the lowered unit on CR11's evaluator", "oi's compiler"),
			fb, d.siForms, scm.Compiles-compiles0, refused, d.b.Live(""), d.b.Held())), 0o644)
	}
	if controls && !d.controls() {
		return 1
	}
	return status
}

// dumpDuo writes the Scheme side's dump, as dumpSide does cross's.
func dumpDuo(path, out string) bool {
	d, err := openDuo(path, false)
	if err != nil {
		fmt.Fprintln(os.Stderr, "boundrun:", err)
		return false
	}
	return writeDump(d.text, d.root, out)
}

// scheme calls the program's global name with args on the machine that ran it.
func (d *duo) scheme(name string, args ...any) any {
	return d.s.M.Call(scm.GlobalRef(d.s.M.LocOf(scm.Intern(name))), args...)
}

// watched is whether the closure mk makes is collected once nothing but the worlds' own edges holds it; keep runs on it first.
func watched(mk func() any, keep func(any)) bool {
	gone := make(chan bool, 1)
	func() {
		c := mk().(*scm.Closure)
		keep(c)
		runtime.AddCleanup(c, func(int) { gone <- true }, 0)
	}()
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

// controls runs the runtime's controls on the machines the program left, a line each.
func (d *duo) controls() bool {
	d.s.M = d.s.Main
	ok := true
	row := func(name string, good bool, detail string) {
		mark := "ok  "
		if !good {
			mark, ok = "FAIL", false
		}
		fmt.Printf("   %s control %s: %s\n", mark, name, detail)
	}
	// a cycle of closures across the worlds, reached by nothing: collected
	row("cycle-collected", watched(func() any { return d.scheme("make_cycle") }, func(any) {}),
		"a Scheme closure and an OCaml one that hold each other, unreachable: collected")
	// the same through an own handle: held by the table until its drop, then collected
	held := watched(func() any { return d.scheme("make_held") }, func(any) {})
	row("cycle-held", !held && d.b.Live("holder") == 1, fmt.Sprintf("a cycle through an own handle: collected %v, %d holder live before its drop", held, d.b.Live("holder")))
	for _, h := range d.b.Handles("holder") {
		d.j.B.Drop("boundrun", h, "holder")
	}
	row("cycle-dropped", watched(func() any { return d.scheme("make_held") }, func(c any) { d.scheme("drop_held", c) }) && d.b.Live("") == 0,
		"the same, its handle dropped: collected, no handle live")
	// a call without the managed worlds' lock
	d.b.Release("boundrun", "managed/baton")
	row("no-baton", trapHas(func() { d.x.I_c_fold(nil, 1) }, "called without lock managed/baton held"), "a call into C without the managed worlds' lock: the trap")
	d.b.Acquire("boundrun", "managed/baton")
	// a call out of another OCaml domain
	done := make(chan string, 1)
	oi.SpawnDomain(oi.NativeFn(1, func(th *oi.Thread, a []oi.Value) oi.Value {
		_, ex := oi.RunTry(func(fr *oi.Frame) oi.Value {
			return oi.Externals["scm_even"](th, []oi.Value{oi.BoxInt(2)})
		}, &oi.Frame{Th: th})
		if ex == nil {
			done <- "no trap"
		} else {
			done <- oi.FormatException(ex.V)
		}
		return oi.Unit
	}), func(*oi.Thread, oi.Value) {})
	oi.Release()
	msg := <-done
	oi.Acquire()
	row("other-domain", strings.Contains(msg, "the boundary has one thread"), msg)
	return ok
}

func trapHas(f func(), want string) bool {
	t := trapOf(f)
	return t != nil && strings.Contains(t.Error(), want)
}
