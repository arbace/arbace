package main

import (
	"fmt"
	"math/big"
	"os"
	"strconv"
	"strings"

	"arbace/ci"
	"arbace/corebound"
	"arbace/crt"
	"arbace/oi"
	"arbace/py"
	"arbace/scm"
)

// callError is an error of a call between two files, as a person reads it: a line for each place. It crosses as the boundary's
// own error (corebound.Thrown), which the caller's language may catch.
type callError struct{ lines []string }

func (e *callError) thrown() *corebound.Thrown {
	last = e.asThrown()
	return last
}

func (e *callError) asThrown() *corebound.Thrown {
	msg := e.lines[0]
	if len(e.lines) > 1 {
		msg += " (" + strings.Join(e.lines[1:], "; ") + ")"
	}
	return &corebound.Thrown{World: "bound", V: e, Msg: msg}
}

// linesOf is a crossing error's lines, one that no call here made its text's.
func linesOf(t *corebound.Thrown) []string {
	if e, ok := t.V.(*callError); ok {
		return e.lines
	}
	return []string{t.Msg}
}

// callerAt is where the call stands: Python's own frame knows its line; elsewhere it is where the caller names the function.
func (c *crossing) callerAt() place {
	if c.from.lang == "py" {
		if t := py.ExtCurrentThread(); t != nil && t.Frame != nil {
			if l := t.Frame.Line(); l > 0 {
				return place{file: t.Frame.Code.Filename, line: int64(l)}
			}
		}
	}
	return c.fromAt
}

// there is what the end that states the types says about them, "" when the caller itself stated them.
func (c *crossing) there(what string) string {
	return fmt.Sprintf("%s: %s %s there", c.typed, c.name, what)
}

var ranges = map[string]string{"s8": "-128 to 127", "s16": "-32768 to 32767", "s32": "-2147483648 to 2147483647",
	"s64": "-9223372036854775808 to 9223372036854775807", "u8": "0 to 255", "u16": "0 to 65535", "u32": "0 to 4294967295",
	"u64": "0 to 18446744073709551615"}

// rangeOf is what a whole number of the type t may be where lang takes it: OCaml's int has 63 bits.
func rangeOf(t *corebound.Itype, lang string) string {
	if lang == "ocaml" && (t.Text == "s64" || t.Text == "u64") {
		return "in OCaml " + map[string]string{"s64": "-4611686018427387904", "u64": "0"}[t.Text] + " to 4611686018427387903"
	}
	return ranges[t.Text]
}

// argument is the error of argument i (from 0), the value v, d in words: which value, and which type the other end states.
func (c *crossing) argument(i int, v any, d string) *callError {
	says := c.saysP[i]
	if r := rangeOf(c.p[i], c.to.lang); r != "" && whole(v) {
		says += ", " + r + ","
	}
	return &callError{[]string{fmt.Sprintf("%s: %s was given %s as argument %d", c.callerAt(), c.name, d, i+1), c.there("takes " + says)}}
}

// result is the error of a result v that is not of the type the other end states.
func (c *crossing) result(v any) *callError {
	says, d := c.saysR, describe(v)
	if a, ok := v.(ci.Arg); ok && c.r[0].K == "string" && a.I == 0 {
		d = "a null pointer"
	}
	if r := rangeOf(c.r[0], c.from.lang); r != "" && whole(v) {
		says += ", " + r + ","
	}
	if c.at == c.typed {
		return &callError{[]string{fmt.Sprintf("%s: %s gave %s back, and it gives %s", c.at, c.name, d, strings.TrimSuffix(says, ","))}}
	}
	return &callError{[]string{fmt.Sprintf("%s: %s gave %s back", c.at, c.name, d), c.there("gives " + says)}}
}

func (c *crossing) count(n int) *callError {
	arg := func(n int) string {
		if n == 1 {
			return "1 argument"
		}
		return fmt.Sprintf("%d arguments", n)
	}
	return &callError{[]string{fmt.Sprintf("%s: %s was called with %s", c.callerAt(), c.name, arg(n)), c.there("takes " + arg(len(c.p)))}}
}

func whole(v any) bool {
	switch v.(type) {
	case int, int64, *big.Int, *py.Int, ci.Arg:
		return true
	}
	return false
}

func quoted(s string) string {
	if r := []rune(s); len(r) > 60 {
		s = string(r[:60]) + "..."
	}
	return "the string " + strconv.Quote(s)
}

// describe is a value of any of the languages in plain words.
func describe(v any) string {
	cut := func(s string) string {
		if r := []rune(s); len(r) > 80 {
			return string(r[:80]) + "..."
		}
		return s
	}
	switch x := v.(type) {
	case *py.Str:
		return quoted(x.String())
	case *py.Int:
		return "the number " + cut(x.Big().String())
	case *py.Bool:
		if x == py.True {
			return "True"
		}
		return "False"
	case *py.Float:
		s := strconv.FormatFloat(x.Value(), 'g', -1, 64)
		if !strings.ContainsAny(s, ".enI") {
			s += ".0"
		}
		return "the number " + s
	case *py.List:
		return "a list of " + items(len(x.Items))
	case *py.Tuple:
		return "a tuple of " + items(len(x.Items))
	case py.Object:
		if v == any(py.None) {
			return "None"
		}
		return "a value of the type " + x.Type().Name
	case int:
		return "the number " + strconv.Itoa(x)
	case int64:
		return "the number " + strconv.FormatInt(x, 10)
	case *big.Int:
		return "the number " + cut(x.String())
	case float64:
		return "the number " + scm.WriteValue(x, false)
	case bool:
		return scm.WriteValue(x, false)
	case *scm.String:
		return quoted(string(x.R))
	case *oi.Bytes:
		return quoted(string(x.B))
	case ci.Arg:
		if x.K == 'f' {
			return describe(x.F)
		}
		return "the number " + strconv.FormatInt(x.I, 10)
	case *scm.Vector:
		return "a vector of " + items(len(x.V))
	case *oi.Block, *oi.Closure, *oi.Custom:
		return cut(oi.Describe(v))
	}
	if v == any(scm.Unspec) {
		return "nothing"
	}
	if xs, ok := members(v); ok {
		return "a list of " + items(len(xs))
	}
	return "the value " + cut(scm.WriteValue(v, false))
}

func items(n int) string {
	if n == 1 {
		return "1 item"
	}
	return fmt.Sprintf("%d items", n)
}

// members is the items of a list of Python's or Scheme's.
func members(v any) ([]any, bool) {
	switch x := v.(type) {
	case *py.List:
		xs := make([]any, len(x.Items))
		for i, y := range x.Items {
			xs[i] = y
		}
		return xs, true
	case *scm.Pair:
		return scm.ListSlice(x)
	}
	return nil, v == any(scm.Null)
}

// crosses is whether v crosses at the type t.
func crosses(op string, from, to corebound.Managed, t *corebound.Itype, v any) (ok bool) {
	defer func() {
		if r := recover(); r != nil {
			if _, trap := r.(*corebound.Trap); !trap {
				panic(r)
			}
		}
	}()
	to.Lower(op, t, from.Lift(op, t, fraction(t, v)))
	return true
}

// wrong is what is wrong with v at the type t in plain words: a list by its first item that does not cross.
func wrong(op string, from, to corebound.Managed, t *corebound.Itype, v any) string {
	xs, ok := []any(nil), false
	if t.K == "list" {
		xs, ok = members(v)
	} else if isArray(t) {
		var set func(int, any)
		if xs, set, ok = arrayItems(v); ok && t.K == "inout" && set == nil {
			return describe(v) + fixed(v)
		}
	}
	if ok {
		for i, x := range xs {
			if !crosses(op, from, to, t.A[0], x) {
				return fmt.Sprintf("a list whose %s item is %s", ordinal(i+1), strings.TrimPrefix(wrong(op, from, to, t.A[0], x), "the number "))
			}
		}
	}
	return describe(v)
}

func ordinal(n int) string {
	switch {
	case n%100 >= 11 && n%100 <= 13:
	case n%10 == 1:
		return fmt.Sprintf("%dst", n)
	case n%10 == 2:
		return fmt.Sprintf("%dnd", n)
	case n%10 == 3:
		return fmt.Sprintf("%drd", n)
	}
	return fmt.Sprintf("%dth", n)
}

// flusher is a world whose buffered output is written out as control leaves it, so that the program's output stands in the
// order its files wrote it.
type flusher interface{ Flush() }

// flush writes out w's output: w by its name, since a function handed over names its home by the world inside this one's.
func flush(j *corebound.Join, w corebound.Managed) { j.World(w.Name()).(flusher).Flush() }

// carry is a call of f in the world to by the world from, its arguments a and its result converted by their types: the one
// adapter of every crossing. c is the crossing (nil: a function handed over as a value).
func carry(j *corebound.Join, c *crossing, op string, from, to corebound.Managed, f any, a []any, p, r []*corebound.Itype) any {
	if len(a) != len(p) {
		if c != nil {
			panic(c.count(len(a)).thrown())
		}
		corebound.Wrong(op, "called with %d arguments, it takes %d", len(a), len(p))
	}
	e := j.Enter(op, from, to)
	defer j.Leave(e)
	xs := make([]any, len(a))
	var backs []func() // what writes C's changes of an array into the caller's
	for i, v := range a {
		if mutant == "arguments" {
			v = a[0]
		}
		converting(func() {
			if k, ok := to.(*cWorld); ok && isArray(p[i]) {
				var back func()
				if xs[i], back = k.lowerArray(op, from, p[i], i, v); back != nil && mutant != "back" {
					backs = append(backs, back)
				}
				return
			}
			xs[i] = to.Lower(op, p[i], from.Lift(op, p[i], fraction(p[i], v)))
		}, func() *callError {
			if c == nil {
				return nil
			}
			return c.argument(i, v, wrong(op, from, to, p[i], v))
		})
	}
	flush(j, from)
	v := j.Apply(e, to, f, xs)
	for _, back := range backs {
		back()
	}
	flush(j, to)
	if len(r) == 0 {
		return nil
	}
	var out any
	converting(func() {
		x := to.Lift(op, r[0], fraction(r[0], v))
		if k, ok := from.(*cWorld); ok {
			out = k.lowerResult(op, r[0], x)
		} else {
			out = from.Lower(op, r[0], x)
		}
	}, func() *callError {
		if c == nil {
			return nil
		}
		return c.result(v)
	})
	return out
}

// fraction is v where a fraction is due and an untyped language gives a whole number: the same number as a fraction, when
// one holds it exactly; a list's items likewise.
func fraction(t *corebound.Itype, v any) any {
	switch t.K {
	case "float":
	case "list":
		switch x := v.(type) {
		case *py.List:
			ys := make([]py.Object, len(x.Items))
			for i, y := range x.Items {
				ys[i] = fraction(t.A[0], y).(py.Object)
			}
			return py.NewList(ys...)
		case *scm.Pair:
			if xs, ok := scm.ListSlice(x); ok {
				for i, y := range xs {
					xs[i] = fraction(t.A[0], y)
				}
				return scm.List(xs...)
			}
		}
		return v
	default:
		return v
	}
	exact := func(n *big.Int) (float64, bool) {
		f, acc := new(big.Float).SetInt(n).Float64()
		return f, acc == big.Exact
	}
	switch x := v.(type) {
	case *py.Int:
		if f, ok := exact(x.Big()); ok {
			return py.NewFloat(f)
		}
	case int64:
		if f, ok := exact(big.NewInt(x)); ok {
			return f
		}
	case *big.Int:
		if f, ok := exact(x); ok {
			return f
		}
	}
	return v
}

// converting runs f, a value's conversion: the boundary's trap out of it is the error why names.
func converting(f func(), why func() *callError) {
	defer func() {
		if r := recover(); r != nil {
			if _, ok := r.(*corebound.Trap); ok {
				if mutant == "checks" {
					return
				}
				if e := why(); e != nil {
					panic(e.thrown())
				}
			}
			panic(r)
		}
	}()
	f()
}

// call is the crossing's call by its importing world.
func (c *crossing) call(j *corebound.Join, op string) func([]any) any {
	return func(a []any) any {
		j.B.MustHold(op, baton)
		from, to := j.World(c.from.lang), j.World(c.to.lang)
		at := c.callerAt()
		arrays := len(given)
		defer func() {
			r := recover()
			defer func() { given = given[:arrays] }()
			switch x := r.(type) {
			case nil:
			case *corebound.Trap:
				panic((&callError{[]string{fmt.Sprintf("%s: the call of %s can't be made: %s", at, c.name, x.Msg),
					fmt.Sprintf("%s: %s is defined there", c.at, c.name)}}).thrown())
			case *corebound.Thrown:
				if _, ok := x.V.(*callError); !ok && x.World != c.from.lang {
					// an error of the called language's, on its way to the caller's: named once, where it first crosses
					if raisedAt[x] == nil {
						raisedAt[x] = []string{fmt.Sprintf("%s: %s ended with an error: %s", at, c.name, x.Msg),
							fmt.Sprintf("%s: %s is defined there", c.at, c.name)}
					}
				}
				last = x
				panic(x)
			default:
				if f, ok := r.(*crt.Fault); ok && crash == nil {
					crash, crashFrom, crashWhy = c, at, overrun(f.Addr)
				}
				panic(r)
			}
		}()
		var f any
		converting(func() { f = to.Named(op, c.name) }, func() *callError {
			return &callError{[]string{fmt.Sprintf("%s: %s was called before %s had defined it", at, c.name, c.to.name),
				fmt.Sprintf("%s: %s is defined there, as the file runs", c.at, c.name)}}
		})
		return carry(j, c, op, from, to, f, a, c.p, c.r)
	}
}

// mutant is the fault own-sample's control asks for: "arguments", every argument the first one's value; "checks", a value of
// another type let through as nothing; "back", an array C changed not written back; "single", a result C declares float left a double.
var mutant = os.Getenv("ARBACE_OWN_MUTANT")

// crash is the call under which the C code crashed, crashFrom the place of it, crashWhy what it did when that is known (overrun).
var (
	crash     *crossing
	crashFrom place
	crashWhy  string
)

// raisedAt is the lines of an error of one language's that crossed into another.
var raisedAt = map[*corebound.Thrown][]string{}

const baton = "managed/baton"

// report writes an error no file caught: its lines.
func report(t *corebound.Thrown) {
	lines := raisedAt[t]
	if lines == nil {
		lines = linesOf(t)
	}
	for _, l := range lines {
		fmt.Fprintln(stderr, l)
	}
}
