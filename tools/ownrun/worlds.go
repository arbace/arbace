package main

import (
	"fmt"
	"os"

	"arbace/corebound"
	"arbace/coreworlds"
	"arbace/oi"
	"arbace/py"
)

var stderr = os.Stderr

// nothing is an import no file makes: a world learns its boundary (which a function handed over needs) from an import alone.
func nothing(lang string) *corebound.Import {
	return &corebound.Import{Name: "arbace_own_nothing", From: lang, World: lang, Call: func([]any) any { return nil }}
}

// pyWorld is the Python file: each file it imports a module of its own, the functions imported from it that module's.
type pyWorld struct {
	*coreworlds.Python
	in    *py.Interp
	mods  map[string]*py.Module
	names map[*corebound.Import]*crossing
}

func newPy(argv []string) *pyWorld {
	py.Configure(joinNUL(argv), "")
	w := &pyWorld{in: py.NewInterp(os.Stdout, os.Stderr), mods: map[string]*py.Module{}, names: map[*corebound.Import]*crossing{}}
	w.in.RecursionLimit = 1000
	w.Python = coreworlds.NewPython("py", w.in)
	return w
}

func joinNUL(xs []string) string {
	s := ""
	for i, x := range xs {
		if i > 0 {
			s += "\x00"
		}
		s += x
	}
	return s
}

// module is the module name, one of the program's files.
func (w *pyWorld) module(name string) *py.Module {
	m := w.mods[name]
	if m == nil {
		m = &py.Module{Name: name, Dict: py.ExtModNS(name)}
		w.mods[name] = m
		py.RegisterBuiltinModule(name, func(*py.Interp) (*py.Module, error) { return m, nil })
	}
	return m
}

func (w *pyWorld) Install(j *corebound.Join, im *corebound.Import) {
	w.Python.Install(j, im)
	c := w.names[im]
	if c == nil {
		return
	}
	var b *py.Builtin
	py.Enter(w.in, func() {
		m, err := py.ExtImportModule("bound")
		if err != nil {
			broken("%v", err)
		}
		b = m.(*py.Module).Dict.GetStr(im.Name).(*py.Builtin)
	})
	b.Name = c.name
	inner := b.Fn
	// how many arguments it takes is this adapter's to say (carry), in the caller's words
	b.Fn = func(args []py.Object, kw []*py.Str) (py.Object, error) {
		im.P = make([]*corebound.Itype, len(args))
		for i := range im.P {
			im.P[i] = &corebound.Itype{}
		}
		return inner(args, kw)
	}
	w.module(c.to.module).Dict.SetStr(c.name, b)
}

// Flush writes out sys.stdout, whatever the program made of it.
func (w *pyWorld) Flush() {
	py.Enter(w.in, func() {
		m, err := py.ExtImportModule("sys")
		if err != nil {
			return
		}
		if o := m.(*py.Module).Dict.GetStr("stdout"); o != nil && o != py.None {
			if f, err := py.GetAttr(o, py.NewStr("flush")); err == nil {
				py.Call(f, nil, nil)
			}
		}
	})
}

// start runs the file, the program itself as __main__: an error it does not catch is reported, its status 1.
func (w *pyWorld) start(f *file, main bool) int {
	ir, err := input(f.run)
	if err != nil {
		broken("%v", err)
	}
	code, err := py.ReadIR(string(ir))
	if err != nil {
		broken("%s: %v", f.name, err)
	}
	py.SetFilename(code, f.name)
	name := f.module
	if main {
		name = "__main__"
	}
	t := w.Load(code, name)
	if t == nil {
		return 0
	}
	w.Flush()
	if e, ok := t.V.(*py.Exception); ok && t.World == "py" {
		py.Enter(w.in, func() { w.in.PrintUncaught(&py.Raised{Exc: e}) })
	} else {
		report(t)
	}
	return 1
}

// mlWorld is the OCaml file.
type mlWorld struct{ *coreworlds.OCaml }

func (w *mlWorld) Flush() { oi.FlushStd() }

// openML reads the library's units and the program's two: the support (the exception another language's error is) and the file.
func openML(dir, support, file string) (lib, prog []*oi.CompUnit, err error) {
	unit := func(path string) (*oi.CompUnit, error) {
		b, err := os.ReadFile(path)
		if err != nil {
			return nil, err
		}
		u, err := oi.ParseUnit(b)
		if err != nil {
			return nil, fmt.Errorf("%s: %v", path, err)
		}
		return u, nil
	}
	names, err := os.ReadFile(dir + "/order.txt")
	if err != nil {
		return nil, nil, err
	}
	for _, n := range fields(string(names)) {
		u, err := unit(dir + "/" + n + ".ae")
		if err != nil {
			return nil, nil, err
		}
		lib = append(lib, u)
	}
	for _, p := range []string{support, file} {
		u, err := unit(p)
		if err != nil {
			return nil, nil, err
		}
		prog = append(prog, u)
	}
	return lib, prog, nil
}
