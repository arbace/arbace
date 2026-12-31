package main

import (
	"fmt"
	"strings"

	"arbace/corebound"
	"arbace/coreread"
)

// place is a line of a person's file, as its messages name it.
type place struct {
	file string
	line int64
}

func (p place) String() string {
	if p.line == 0 {
		return p.file
	}
	return fmt.Sprintf("%s:%d", p.file, p.line)
}

// file is one of the program's files: its language, its name as given, what runs (C's linked node program for the C files
// together, OCaml's Lambda, Python's IR, the Scheme text itself), and for Python and Scheme the module it is to the others.
type file struct {
	lang, name, run, module string
}

// crossing is a call one file makes of another's function: its name, the two ends, the types, and the end that states them with
// its own words for each ("a long").
type crossing struct {
	name       string
	from, to   *file
	fromAt, at place
	p, r       []*corebound.Itype
	typed      place
	saysP      []string
	saysR      string
}

type table struct {
	order     []*file // the start's order, the program last
	files     map[string]*file
	crossings []*crossing
	c         string            // the linked node program of the C files, "" without any
	mainFile  *file             // the C file that defines main, nil
	ocaml     map[string]string // :lib the library's directory, :support the unit of the foreign exception
	scheme    map[string]string // :psyntax its expanded text, :lib the libraries' directory
}

func bad(format string, a ...any) { panic(fmt.Errorf(format, a...)) }

func str(m coreread.Map, k string) string {
	s, ok := m.Get(k).(string)
	if !ok {
		bad("the table's :%s is no string: %v", k, m.Get(k))
	}
	return s
}

func opt(m coreread.Map, k string) string {
	s, _ := m.Get(k).(string)
	return s
}

func vec(m coreread.Map, k string) coreread.Vec {
	v, _ := m.Get(k).(coreread.Vec)
	return v
}

func placeOf(x any) place {
	v, ok := x.(coreread.Vec)
	if !ok || len(v) != 2 {
		bad("the table's place %v", x)
	}
	n, _ := v[1].(int64)
	return place{file: v[0].(string), line: n}
}

func strs(m coreread.Map, k string) map[string]string {
	out := map[string]string{}
	if x, ok := m.Get(k).(coreread.Map); ok {
		for i, key := range x.K {
			out[string(key.(coreread.Kw))] = x.V[i].(string)
		}
	}
	return out
}

func readTable(path string) (t *table, err error) {
	defer func() {
		if r := recover(); r != nil {
			e, ok := r.(error)
			if !ok {
				panic(r)
			}
			err = e
		}
	}()
	b, err := input(path)
	if err != nil {
		return nil, err
	}
	fs, err := coreread.Read("ownrun", string(b))
	if err != nil {
		return nil, err
	}
	m, ok := fs[0].(coreread.Map)
	if !ok || len(fs) != 1 {
		bad("%s holds no table", path)
	}
	t = &table{files: map[string]*file{}, c: opt(m, "c"), ocaml: strs(m, "ocaml"), scheme: strs(m, "scheme")}
	for _, x := range vec(m, "files") {
		f := x.(coreread.Map)
		n := &file{lang: string(f.Get("lang").(coreread.Kw)), name: str(f, "name"), run: opt(f, "run"), module: opt(f, "module")}
		t.files[n.name] = n
		t.order = append(t.order, n)
	}
	t.mainFile = t.files[opt(m, "c-main")]
	for _, x := range vec(m, "crossings") {
		c := x.(coreread.Map)
		n := &crossing{name: str(c, "name"), fromAt: placeOf(c.Get("from")), at: placeOf(c.Get("to")), typed: placeOf(c.Get("typed")),
			saysR: opt(c, "says-r")}
		n.from, n.to = t.files[n.fromAt.file], t.files[n.at.file]
		if n.from == nil || n.to == nil {
			bad("the crossing %s is of a file the table has not", n.name)
		}
		sig, ok := c.Get("sig").(coreread.List)
		if !ok || len(sig) != 3 {
			bad("the crossing %s has the signature %v", n.name, c.Get("sig"))
		}
		n.p, n.r = itypes(sig[1]), itypes(sig[2])
		for _, s := range vec(c, "says-p") {
			n.saysP = append(n.saysP, s.(string))
		}
		if len(n.saysP) != len(n.p) {
			bad("the crossing %s names %d of its %d types", n.name, len(n.saysP), len(n.p))
		}
		t.crossings = append(t.crossings, n)
	}
	return t, nil
}

func itypes(x any) []*corebound.Itype {
	out := []*corebound.Itype{}
	for _, y := range x.(coreread.Vec) {
		out = append(out, itype(y))
	}
	return out
}

var ints = map[string]struct {
	bits   int
	signed bool
}{"s8": {8, true}, "s16": {16, true}, "s32": {32, true}, "s64": {64, true}, "u8": {8, false}, "u16": {16, false}, "u32": {32, false}}

// itype is the interface type of a form (doc/core/SPEC.md §36.2's), a function's calls by carry.
func itype(x any) *corebound.Itype {
	switch t := x.(type) {
	case coreread.Sym:
		n := string(t)
		if i, ok := ints[n]; ok {
			return &corebound.Itype{K: "int", Text: n, Bits: i.bits, Signed: i.signed}
		}
		switch n {
		case "u64":
			return &corebound.Itype{K: "u64", Text: n, Bits: 64}
		case "f64", "f32": // f32: an item of a C array of float, or what a function C declares float gives it
			return &corebound.Itype{K: "float", Text: n}
		case "bool", "char", "string", "bytes":
			return &corebound.Itype{K: n, Text: n}
		}
	case coreread.List:
		h, _ := t[0].(coreread.Sym)
		it := &corebound.Itype{K: string(h), Text: textOf(x)}
		switch h {
		case "list", "option", "tuple", "array", "inout":
			for _, y := range t[1:] {
				it.A = append(it.A, itype(y))
			}
			return it
		case "fn":
			it.A, it.R = itypes(t[1]), itypes(t[2])
			it.Ad = func(j *corebound.Join, op string, from, to corebound.Managed, f any, a []any) any {
				return carry(j, nil, op, from, to, f, a, it.A, it.R)
			}
			return it
		}
	}
	bad("no type %v", x)
	return nil
}

func textOf(x any) string {
	parts := func(xs []any) string {
		var out []string
		for _, y := range xs {
			out = append(out, textOf(y))
		}
		return strings.Join(out, " ")
	}
	switch t := x.(type) {
	case coreread.List:
		return "(" + parts(t) + ")"
	case coreread.Vec:
		return "[" + parts(t) + "]"
	}
	return fmt.Sprint(x)
}
