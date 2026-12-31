package main

import (
	"fmt"
	"os"
	"strings"

	"arbace/ci"
	_ "arbace/cix86" // functions of machine code
	"arbace/corebound"
	"arbace/crt"
)

// cWorld is the program's C files, linked with the C library into one node program on ci's machine: a world like the others, so
// that C calls and is called through the one adapter. Its values are a call's words (ci.Arg).
type cWorld struct {
	j       *corebound.Join
	p       *ci.Prog
	t       *ci.Thread
	w       *corebound.World
	start   *ci.Func
	entry   *ci.Func // what the C library's start calls: the whole program (bracket)
	main    *ci.Func // the C files' main
	fflush  *ci.Func
	inFlush bool
	args    []ci.Arg // what the start gives main
	name    string
}

// nullPointer is C's null pointer where a text is due.
type nullPointer struct{}

func openC(nodes, name string, b *corebound.Boundary) (c *cWorld, err error) {
	text, err := input(nodes)
	if err != nil {
		return nil, err
	}
	tops, err := ci.Parse(string(text))
	if err != nil {
		return nil, err
	}
	m := crt.NewMem()
	sys := crt.NewSys(m, os.Stdin, os.Stdout, os.Stderr)
	// not sys.Inherit: it gives the runner's own 0 and 1 up to C, and here the other languages write to them too
	sys.StartWith()
	sys.StdFiles = [3]*os.File{os.Stdin, os.Stdout, os.Stderr}
	p := ci.NewProg(sys)
	p.Env = os.Environ()
	l := ci.NewLoader(p)
	for _, t := range tops {
		l.Top(t)
	}
	if l.Start == nil || l.Entry == nil {
		return nil, fmt.Errorf("%s has no start", nodes)
	}
	c = &cWorld{p: p, t: p.Main, start: l.Start, entry: l.Entry, fflush: p.ByName["fflush"], name: name}
	c.w = corebound.OpenStarted(name, p, m, b)
	real := *l.Entry
	c.main = &real
	return c, nil
}

// bracket runs body between the C library's start and its end, as main: its status main's.
func (c *cWorld) bracket(argv []string, body func() int) int {
	c.entry.Code = nil
	c.entry.Native = func(_ *ci.Thread, a []ci.Arg) ci.Arg {
		c.args = a
		return ci.Arg{K: 'i', I: int64(body())}
	}
	st, fault := c.p.RunMain(c.start, c.entry, argv)
	if fault != nil {
		reportCrash(fault.Error(), c.name)
	}
	return st
}

// reportCrash tells the end of the program by the C code's crash, msg the machine's "WHAT at ADDRESS in F < CALLER < ...": the call from
// another file it happened under, or the C files when there is none.
func reportCrash(msg, files string) {
	what, in, _ := strings.Cut(msg, " in ")
	if strings.HasPrefix(what, "integer division") {
		what, _, _ = strings.Cut(what, " at ")
	}
	var fs []string
	for _, f := range strings.Split(in, " < ") {
		if strings.Contains(f, "libc_start_main") || crash != nil && f == crash.name {
			break
		}
		fs = append(fs, f)
	}
	if crashWhy != "" {
		what = crashWhy
	}
	if len(fs) > 0 {
		what += ", in " + strings.Join(fs, ", called by ")
	}
	if crash == nil {
		fmt.Fprintf(stderr, "%s: the C code crashed: %s\n", files, what)
		return
	}
	fmt.Fprintf(stderr, "%s: %s crashed: %s\n%s: %s is defined there\n", crashFrom, crash.name, what, crash.at, crash.name)
}

// runMain is C's main called with the program's arguments.
func (c *cWorld) runMain() int { return int(int32(c.p.Call(c.t, c.main, c.args).I)) }

func (c *cWorld) Name() string { return "c" }

// Flush writes out C's buffered output (fflush of every stream).
func (c *cWorld) Flush() {
	if c.fflush == nil || c.inFlush {
		return
	}
	c.inFlush = true
	defer func() { c.inFlush = false }()
	c.p.Call(c.t, c.fflush, []ci.Arg{{K: 'i'}})
}

// Ends is whether r ends the program: C's exit, or its crash.
func (c *cWorld) Ends(r any) bool {
	switch r.(type) {
	case *crt.Exit, *crt.Fault:
		return true
	}
	return false
}

func (c *cWorld) Lift(op string, t *corebound.Itype, v any) any {
	a := v.(ci.Arg)
	switch t.K {
	case "int":
		return corebound.LiftInt(a.I, t.Bits, t.Signed)
	case "u64":
		return uint64(a.I)
	case "bool":
		return int32(a.I) != 0
	case "float":
		return a.F
	case "string":
		if a.I == 0 {
			corebound.Wrong(op, "a null pointer is no text")
		}
		return corebound.LiftString(op, "c", "wtf8", c.w.CString(op, uint64(a.I)))
	}
	corebound.Wrong(op, "%s does not cross to C", t.Text)
	return nil
}

func (c *cWorld) Lower(op string, t *corebound.Itype, x any) any {
	if t.K == "string" {
		return ci.Arg{K: 'i', I: int64(c.w.CopyIn(op, cText(op, x), true))}
	}
	return c.word(op, t, x)
}

// lowerResult is x given back to C: a text is a copy of malloc's, C's from then on.
func (c *cWorld) lowerResult(op string, t *corebound.Itype, x any) any {
	if t.K != "string" {
		return c.word(op, t, x)
	}
	b := append(cText(op, x), 0)
	p := c.w.Malloc(op, uint64(len(b)))
	c.w.M.Put(p, b)
	return ci.Arg{K: 'i', I: int64(p)}
}

func cText(op string, x any) []byte {
	b := []byte(x.(string))
	for _, y := range b {
		if y == 0 {
			corebound.Wrong(op, "a text that holds the character 0, which ends a C string")
		}
	}
	return b
}

func (c *cWorld) word(op string, t *corebound.Itype, x any) ci.Arg {
	switch t.K {
	case "int":
		return ci.Arg{K: 'i', I: corebound.LowerInt(op, t.Text, x.(int64), t.Bits, t.Signed)}
	case "u64":
		return ci.Arg{K: 'i', I: int64(x.(uint64))}
	case "bool":
		return ci.Arg{K: 'i', I: corebound.LowerBool(x.(bool))}
	case "float":
		if t.Text == "f32" && mutant != "single" { // a result C declares float: ci rounds what C's functions return, not a native's
			return ci.Arg{K: 'f', F: float64(float32(x.(float64)))}
		}
		return ci.Arg{K: 'f', F: x.(float64)}
	}
	corebound.Wrong(op, "%s does not cross to C", t.Text)
	return ci.Arg{}
}

func (c *cWorld) Named(op, name string) any { return c.w.Fn(op, name) }

// Call calls the C function f: an error that crossed into C and had to stop there (Install) is the caller's again, C's frames left.
func (c *cWorld) Call(_ *corebound.Entry, f any, args []any) (r any, t *corebound.Thrown) {
	as := make([]ci.Arg, len(args))
	for i, a := range args {
		as[i] = a.(ci.Arg)
	}
	sp, top, depth := c.t.SP, c.t.Top, c.t.Depth
	defer func() {
		if x := recover(); x != nil {
			s, ok := x.(*stopped)
			if !ok {
				panic(x)
			}
			c.t.SP, c.t.Top, c.t.Depth = sp, top, depth
			r, t = nil, s.t
		}
	}()
	return c.p.Call(c.t, f.(*ci.Func), as), nil
}

// stopped is an error on its way out of C, which has no exceptions: C's calls are left at once, none of their code run.
type stopped struct{ t *corebound.Thrown }

// Install makes the import im the function C declares and no C file defines.
func (c *cWorld) Install(j *corebound.Join, im *corebound.Import) {
	c.j = j
	op := "bound.import " + im.Name
	c.w.SetNative(op, im.Name, func(_ *ci.Thread, a []ci.Arg) ci.Arg {
		xs := make([]any, len(a))
		for i, y := range a {
			xs[i] = y
		}
		defer func() {
			if x := recover(); x != nil {
				if t := corebound.TrapOf(x); t != nil {
					panic(&stopped{t})
				}
				panic(x)
			}
		}()
		r := im.Call(xs)
		if r == nil {
			return ci.Arg{K: 'i'}
		}
		return r.(ci.Arg)
	})
}
