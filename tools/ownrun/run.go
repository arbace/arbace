package main

import (
	"runtime/debug"
	"strings"

	"arbace/corebound"
	"arbace/coreworlds"
	"arbace/crt"
	"arbace/oi"
	"arbace/scm"
)

// last is the error that crossed last, what an uncaught one's report is made from where a language keeps only its text.
var last *corebound.Thrown

func run(path string, args []string) int {
	t, err := readTable(path)
	if err != nil {
		broken("%v", err)
	}
	program := t.order[len(t.order)-1]
	argv := append([]string{program.name}, args...)
	b := corebound.NewBoundary()
	b.DeclareLock(baton, 1)
	b.Acquire("ownrun", baton)
	var (
		c  *cWorld
		p  *pyWorld
		s  *schemeWorld
		ml *mlWorld
		ws []corebound.Managed
	)
	var lib, prog []*oi.CompUnit
	var cNames []string
	for _, f := range t.order {
		switch f.lang {
		case "c":
			cNames = append(cNames, f.name)
		case "py":
			p = newPy(argv)
			ws = append(ws, p)
		case "scheme":
			s = &schemeWorld{Scheme: coreworlds.NewScheme("scheme"), names: map[*corebound.Import]*crossing{}}
			ws = append(ws, s)
		case "ocaml":
			ml = &mlWorld{coreworlds.NewOCaml("ocaml")}
			ws = append(ws, ml)
			if lib, prog, err = openML(t.ocaml["lib"], t.ocaml["support"], f.run); err != nil {
				broken("%v", err)
			}
		default:
			broken("no language %s", f.lang)
		}
	}
	if t.c != "" {
		if c, err = openC(t.c, strings.Join(cNames, ", "), b); err != nil {
			broken("%v", err)
		}
		ws = append(ws, c)
	}
	j := corebound.NewJoin(b, []string{baton}, ws)
	ims := []*corebound.Import{}
	for _, w := range ws {
		if w.Name() != "c" {
			ims = append(ims, nothing(w.Name()))
		}
	}
	for _, x := range t.crossings {
		im := &corebound.Import{Name: x.name, From: x.from.lang, World: x.to.lang, P: x.p, R: x.r}
		switch x.from.lang {
		case "py":
			im.Name = x.to.module + "." + x.name
			p.names[im] = x
		case "scheme":
			im.Name = mark + x.to.module + ":" + x.name
			s.names[im] = x
		}
		im.Call = x.call(j, "bound.import "+x.name)
		ims = append(ims, im)
	}
	j.Install(ims, nil)

	// body starts the files in order: the program's status, or that of the file that ended it before. end is C's exit or crash under
	// OCaml's frames, raised again below them
	var end any
	body := func(startML func()) (st int) {
		defer func() {
			r := recover()
			switch x := r.(type) {
			case nil:
			case *coreworlds.PyExit:
				st = x.Code()
			case *scm.Uncaught, *scm.ExitPanic, *scm.Raise:
				st = scm.Report(func() { panic(r) })
			case *oi.ExitSignal, *oi.FatalError, *oi.Exn, *oi.InternalError:
				if p != nil {
					p.End(0)
				}
				panic(r)
			case *crt.Exit, *crt.Fault:
				end = r
			case *stopped:
				report(x.t)
				st = 1
			case *corebound.Thrown:
				report(x)
				st = 1
			default:
				broken("%v\n%s", r, debug.Stack())
			}
			if p != nil {
				st = p.End(st)
			}
			if s != nil {
				scm.FlushAll()
			}
		}()
		for i, f := range t.order {
			main := i == len(t.order)-1
			switch f.lang {
			case "c":
				if main {
					return c.runMain()
				}
			case "py":
				if st := p.start(f, main); st != 0 || main {
					return st
				}
			case "scheme":
				if st, ended := s.start(t, f, argv); ended || main {
					return st
				}
			case "ocaml":
				startML()
				if main {
					return 0
				}
			}
		}
		return 0
	}
	whole := func() int { return body(nil) }
	if ml != nil {
		whole = func() int {
			return oi.RunEmbedded(lib, prog, argv, stderr, func(th *oi.Thread, start func()) int {
				ml.Th = th
				return body(start)
			})
		}
	}
	if c == nil {
		return whole()
	}
	return c.bracket(argv, func() int {
		st := whole()
		if end != nil {
			panic(end)
		}
		return st
	})
}
