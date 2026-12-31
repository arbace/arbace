package main

import (
	"fmt"
	"os"
	"path/filepath"
	"slices"
	"strconv"
	"strings"

	"arbace/corebound"
	"arbace/coreworlds"
	"arbace/scm"
)

func fields(s string) []string { return strings.Fields(s) }

// schemeWorld is the Scheme file, expanded by psyntax on si's machine: each file it imports a library, the names it defines for
// the others found by the symbols its program sets (exported).
type schemeWorld struct {
	*coreworlds.Scheme
	m     *scm.M
	names map[*corebound.Import]*crossing
}

const mark = "own:"

func (w *schemeWorld) Named(op, name string) any { return w.Scheme.Named(op, mark+name) }

func (w *schemeWorld) Flush() { scm.FlushAll() }

func (w *schemeWorld) Install(j *corebound.Join, im *corebound.Import) {
	w.Scheme.Install(j, im)
	if c := w.names[im]; c != nil {
		scm.LookupPrim(im.Name).Name = c.name
	}
}

func sym(s string) any { return scm.Intern(s) }

// library is the form of the library of the file f: the names the program calls there, each its import's procedure.
func (w *schemeWorld) library(module string) any {
	ex, body := []any{sym("export")}, []any{}
	for im, c := range w.names {
		if c.to.module == module {
			ex = append(ex, sym(c.name))
			w.m.LocOf(scm.Intern(im.Name)).V = scm.LookupPrim(im.Name)
			body = append(body, scm.List(sym("define"), sym(c.name), scm.List(sym(mark+"value"), scm.List(sym("quote"), sym(im.Name)))))
		}
	}
	get := scm.List(sym("rename"), scm.List(sym("only"), bootstrap, sym("symbol-value")), scm.List(sym("symbol-value"), sym(mark+"value")))
	return scm.ListTail(append([]any{sym("library"), scm.List(sym(module)), scm.ListTail(ex, scm.Null),
		scm.List(sym("import"), scm.List(sym("rnrs"), sym("base")), get)}, body...), scm.Null)
}

var bootstrap = scm.List(sym("psyntax"), sym("system"), sym("$bootstrap"))

// halt ends the program with a sentence of what is wrong in it: status 1.
func halt(format string, a ...any) {
	scm.FlushAll()
	fmt.Fprintf(os.Stderr, format+"\n", a...)
	panic(&scm.ExitPanic{Code: 1})
}

// loads is whether a library the form imports has a load of its own, which is then the one meant.
func loads(form any) bool {
	switch l := form.(type) {
	case *scm.Pair:
		if headOf(l) == "chezscheme" || headOf(l) == "load" {
			return true
		}
		return loads(l.Car) || loads(l.Cdr)
	case *scm.Symbol:
		return l.Name == "load"
	}
	return false
}

// loaded is the program's forms with the forms of FILE where a form of its own is (load "FILE"), FILE beside the program; what FILE
// imports, the program imports.
func loaded(name, dir string, forms []any, within []string) []any {
	if len(forms) > 0 && headOf(forms[0]) == "import" && loads(forms[0]) {
		return forms
	}
	out, imports := []any{}, []any{}
	for _, f := range forms {
		l, ok := scm.ListSlice(f)
		var s *scm.String
		if ok && len(l) == 2 && headOf(f) == "load" {
			s, _ = l[1].(*scm.String)
		}
		if s == nil {
			out = append(out, f)
			continue
		}
		file := string(s.R)
		path := file
		if !filepath.IsAbs(path) {
			path = filepath.Join(dir, file)
		}
		if slices.Contains(within, path) {
			halt("%s: load: %s loads itself", name, file)
		}
		b, err := os.ReadFile(path)
		if err != nil {
			halt("%s: load: there is no file %s beside it", name, file)
		}
		more, _ := scm.ReadProgram(string(b))
		more = loaded(file, filepath.Dir(path), more, append(within, path))
		if len(more) > 0 && headOf(more[0]) == "import" {
			im, _ := scm.ListSlice(more[0])
			imports, more = append(imports, im[1:]...), more[1:]
		}
		out = append(out, more...)
	}
	if len(imports) > 0 {
		if len(out) > 0 && headOf(out[0]) == "import" {
			im, _ := scm.ListSlice(out[0])
			out[0] = scm.ListTail(append(append([]any{}, im...), imports...), scm.Null)
		} else {
			first := scm.ListTail(append([]any{sym("import"), scm.List(sym("rnrs"))}, imports...), scm.Null)
			out = append([]any{first}, out...)
		}
	}
	return out
}

// exported is the program's forms with each name of names handed out right after its definition, and (rnrs) imported by a program
// that imports nothing.
func exported(forms []any, names map[string]bool) []any {
	out := []any{}
	i := 0
	if len(forms) > 0 && headOf(forms[0]) == "import" {
		out, i = append(out, forms[0]), 1
	} else {
		out = append(out, scm.List(sym("import"), scm.List(sym("rnrs"))))
	}
	if len(names) > 0 {
		set := scm.List(sym("rename"), scm.List(sym("only"), bootstrap, sym("set-symbol-value!")), scm.List(sym("set-symbol-value!"), sym(mark+"set!")))
		im, _ := scm.ListSlice(out[0])
		out[0] = scm.ListTail(append(append([]any{}, im...), set), scm.Null)
	}
	for _, f := range forms[i:] {
		out = append(out, f)
		if n, _, ok := defined(f); ok && names[n] {
			out = append(out, scm.List(sym(mark+"set!"), scm.List(sym("quote"), sym(mark+n)), sym(n)))
		}
	}
	return out
}

func headOf(x any) string {
	if p, ok := x.(*scm.Pair); ok {
		if s, ok := p.Car.(*scm.Symbol); ok {
			return s.Name
		}
	}
	return ""
}

// defined is the name a top-level form defines and the numbers of arguments it takes, [min, max] (max -1: any; nil: not known).
func defined(x any) (string, []int, bool) {
	if headOf(x) != "define" {
		return "", nil, false
	}
	p, ok := x.(*scm.Pair).Cdr.(*scm.Pair)
	if !ok {
		return "", nil, false
	}
	params := func(l any) []int {
		n := 0
		for {
			q, ok := l.(*scm.Pair)
			if !ok {
				break
			}
			n, l = n+1, q.Cdr
		}
		if l == any(scm.Null) {
			return []int{n, n}
		}
		return []int{n, -1}
	}
	if s, ok := p.Car.(*scm.Symbol); ok {
		if v, ok := p.Cdr.(*scm.Pair); ok && headOf(v.Car) == "lambda" {
			if l, ok := v.Car.(*scm.Pair).Cdr.(*scm.Pair); ok {
				return s.Name, params(l.Car), true
			}
		}
		return s.Name, nil, true
	}
	if q, ok := p.Car.(*scm.Pair); ok {
		if s, ok := q.Car.(*scm.Symbol); ok {
			return s.Name, params(q.Cdr), true
		}
	}
	return "", nil, false
}

// start expands and runs the file. ended is whether the program ends with it: an exit, or an error no handler took, reported as
// Chez reports it.
func (w *schemeWorld) start(t *table, f *file, argv []string) (st int, ended bool) {
	ended = true
	src, err := os.ReadFile(f.run)
	if err != nil {
		broken("%v", err)
	}
	pp, err := os.ReadFile(t.scheme["psyntax"])
	if err != nil {
		broken("%v", err)
	}
	names, modules := map[string]bool{}, map[string]bool{}
	for _, c := range t.crossings {
		if c.to == f {
			names[c.name] = true
		}
		if c.from == f {
			modules[c.to.module] = true
		}
	}
	scm.CommandLine = argv
	scm.GCTune()
	w.m = scm.NewM()
	w.Scheme.M, w.Scheme.Main = w.m, w.m
	st = scm.Report(func() {
		defer w.uncaught()
		w.m.Boot(scm.ReadAllString(string(pp)))
		w.m.SetLibraryPath([]string{t.scheme["lib"], t.scheme["dir"]})
		for m := range modules {
			w.m.Call(w.m.Psyntax("library-expander"), w.library(m))
		}
		scm.R7RS = false
		forms, _ := scm.ReadProgram(string(src))
		w.m.RunProgram(exported(loaded(f.name, t.scheme["dir"], forms, []string{f.run}), names))
		ended = false
	})
	return st, ended
}

// uncaught reports an error of another file's that no handler of the Scheme file took by its own lines, and ends with status 1.
func (w *schemeWorld) uncaught() {
	r := recover()
	if u, ok := r.(*scm.Uncaught); ok && !u.Reported && last != nil {
		if scm.LookupPrim("foreign-condition?").Fn([]any{u.Obj}) == any(true) && strings.Contains(scm.ConditionMessage(u.Obj), last.Msg) {
			scm.FlushAll()
			report(last)
			panic(&scm.ExitPanic{Code: 1})
		}
	}
	if r != nil {
		panic(r)
	}
}

// lines counts the lines of the text the reader has taken.
type lines struct {
	s       []rune
	i, line int
}

func (l *lines) ReadChar() (rune, bool) {
	c, ok := l.PeekChar()
	if ok {
		l.i++
		if c == '\n' {
			l.line++
		}
	}
	return c, ok
}

func (l *lines) PeekChar() (rune, bool) {
	if l.i >= len(l.s) {
		return 0, false
	}
	return l.s[l.i], true
}

// blank passes what stands before a datum, so that line is the datum's.
func (l *lines) blank() {
	for {
		c, ok := l.PeekChar()
		switch {
		case !ok:
			return
		case c == ';':
			for ok && c != '\n' {
				c, ok = l.ReadChar()
			}
		case c == ' ' || c == '\t' || c == '\n' || c == '\r' || c == '\f':
			l.ReadChar()
		default:
			return
		}
	}
}

// schemeFace prints what the file defines and imports: (define NAME LINE MIN MAX), MIN nil when the count is not known, and
// (import LINE NAME) for each library of one name; every symbol of the text in (symbols ...).
func schemeFace(path string) (st int) {
	b, err := os.ReadFile(path)
	if err != nil {
		fmt.Fprintln(stderr, "arbace:", err)
		return 70
	}
	src := &lines{s: []rune(string(b)), line: 1}
	line := 1 // the datum's being read
	defer func() {
		if r := recover(); r != nil {
			msg := fmt.Sprint(r)
			switch x := r.(type) {
			case *scm.Uncaught:
				msg = scm.ConditionMessage(x.Obj)
			case *scm.Raise:
				msg = scm.ConditionMessage(x.Obj)
			}
			msg = strings.TrimPrefix(msg, "Exception: ")
			if i := strings.Index(msg, " at char "); i > 0 {
				msg = msg[:i]
			}
			at := src.line
			if strings.HasPrefix(msg, "unexpected end-of-file") {
				msg, at = "the form that starts here is not closed: a ) or a quote is missing", line
			}
			fmt.Printf("(error %d %s)\n", at, strconv.Quote(msg))
			st = 2
		}
	}()
	scm.NewM()
	seen := map[string]bool{}
	var walk func(x any)
	walk = func(x any) {
		for {
			switch y := x.(type) {
			case *scm.Symbol:
				seen[y.Name] = true
			case *scm.Pair:
				walk(y.Car)
				x = y.Cdr
				continue
			case *scm.Vector:
				for _, z := range y.V {
					walk(z)
				}
			}
			return
		}
	}
	for {
		src.blank()
		line = src.line
		d := scm.ReadDatum(src)
		if d == any(scm.Eof) {
			break
		}
		walk(d)
		if n, c, ok := defined(d); ok {
			if c == nil {
				fmt.Printf("(define %s %d nil nil)\n", strconv.Quote(n), line)
			} else {
				fmt.Printf("(define %s %d %d %d)\n", strconv.Quote(n), line, c[0], c[1])
			}
		}
		if headOf(d) == "import" {
			sets, _ := scm.ListSlice(d.(*scm.Pair).Cdr)
			for _, s := range sets {
				renamed := false
				for {
					h := headOf(s)
					if h == "prefix" || h == "rename" {
						renamed = true
					}
					if h != "only" && h != "except" && h != "prefix" && h != "rename" && h != "for" && h != "library" {
						break
					}
					q, ok := s.(*scm.Pair).Cdr.(*scm.Pair)
					if !ok {
						break
					}
					s = q.Car
				}
				if p, ok := s.(*scm.Pair); ok && p.Cdr == any(scm.Null) && headOf(s) != "" {
					fmt.Printf("(import %d %s %v)\n", line, strconv.Quote(headOf(s)), renamed)
				}
			}
		}
	}
	fmt.Print("(symbols")
	for n := range seen {
		fmt.Print(" ", strconv.Quote(n))
	}
	fmt.Println(")")
	return 0
}
