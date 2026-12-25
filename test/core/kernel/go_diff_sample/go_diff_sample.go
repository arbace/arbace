// The faults random Go programs found on Arbace's roads (doc/core/SPEC.md §28.13), each reduced to a function: its answer, by
// Go's own toolchain, is go_diff_sample.out. select-elem, select-literal, paren-literal, nil-spread, loop-vars, param-inc,
// nil-assert, big-rune, type-names; and ordinary programs' (go-ordinary-1225, core-go-literals-1225, core-go-locals-1225):
// for-ever, errors-as, two-types, index-value, local-names, var-lines; go-ordinary-2-1225: shadow-true; goi-rest-1225:
// struct-tag, pull, local-alias.
package main

import (
	"errors"
	"fmt"
	"iter"
	"reflect"
	"runtime"
)

func tr(s string) string { fmt.Println("tr", s); return s }

// a select's receive into an element, a map's or an array's, its operands evaluated in the clause chosen alone
func selectElem() {
	m := map[string]int{}
	c, d := make(chan int, 1), make(chan int, 1)
	var a [3]int
	var ok bool
	var p struct{ x, y int }
	c <- 5
	select {
	case m[tr("k")] = <-c:
	case a[len(tr("no"))] = <-d:
	}
	c <- 6
	select {
	case a[1], ok = <-c:
	}
	c <- 7
	select {
	case p.y = (<-c):
	case <-d:
	}
	fmt.Println(m, a, ok, p)
}

// a literal sent in a select's clause: its type the channel's element's
func selectLiteral() {
	c := make(chan uint8, 2)
	f := make(chan float32, 1)
	never := make(chan int)
	select {
	case c <- 200:
	}
	select {
	case f <- 1:
	case <-never:
	}
	fmt.Println(<-c+100, <-f/2)
}

// a parenthesized literal under && and ||
func parenLiteral() {
	a := len(fmt.Sprint(1)) == 1
	b := a && (false)
	c := (true) || a
	d := a && (false || a)
	fmt.Println(a, b, c, d)
}

func va(k int, xs ...uint8) (int, bool, []uint8) { return len(xs), xs == nil, xs }

// a variadic parameter given nil...: a nil slice, not a missing value
func nilSpread() {
	n, isNil, xs := va(1, nil...)
	fmt.Println(n, isNil, xs)
	fmt.Println(va(1, nil...))
	fmt.Println(append([]int{1}, nil...), append([]int(nil), nil...) == nil)
}

// a three-clause loop's variables: one an iteration, copied before the post statement
func loopVars() {
	var fs []func() int
	for i, j := 0, 10; i < j; i, j = i+2, j-1 {
		fs = append(fs, func() int { i += 4; return i }, func() int { j++; return j })
		i++
	}
	for i := 0; i < 4; i++ {
		fs = append(fs, func() int { i += 4; return i })
		if i == 1 {
			i++
			continue
		}
	}
	for i, f := range fs {
		fmt.Println(i, f(), f())
	}
}

type num interface{ ~int8 | ~float32 | ~complex64 }

func step[T num](x T) (T, T) { x++; y := x; y--; y--; return x, y }

// ++ and -- on a type parameter's value: each instance's own, wrapping at its width
func paramInc() {
	fmt.Println(step(int8(127)))
	fmt.Println(step(float32(1.5)))
	fmt.Println(step(complex64(1i)))
}

func try(s string, f func()) {
	defer func() { fmt.Println(s, recover()) }()
	f()
}

// a nil interface asserted: to a type, the message names the static interface; to an interface, none
func nilAssert() {
	var x any
	var e error
	try("any to int", func() { _ = x.(int) })
	try("any to Stringer", func() { _ = x.(fmt.Stringer) })
	try("any to any", func() { _ = x.(any) })
	try("error to Stringer", func() { _ = e.(fmt.Stringer) })
	x = 1
	try("int to Stringer", func() { _ = x.(fmt.Stringer) })
	try("int to string", func() { _ = x.(string) })
}

// an untyped rune constant beyond int64, its value the declaration's
func bigRune() {
	const k = 'a' << 66
	const m = -k + 1
	fmt.Println(float64(k), k>>66 == 'a', m>>66)
}

type lo struct{}
type hi = lo
type box[E any] struct{ e E }
type yes struct{}

func (yes) Q(...int) error { return nil }

// a type's text in a failed assertion's message, and the text that names a generic type's instance: gc's two
func typeNames() {
	type loc struct{}
	var x any = yes{}
	try("exported", func() { _ = x.(interface{ B(int, ...string) (int, error); A() }) })
	try("unexported", func() { _ = x.(interface{ q(func(interface{ lo() })); Q(...int) error; C(chan (<-chan loc)) }) })
	try("nil", func() { _ = any(nil).(interface{ M(struct{ n int "t"; lo; error }) }) })
	try("static", func() { _ = interface{ Q(...int) error }(yes{}).(interface{ q() }) })
	var y interface{ Q(...int) error }
	try("static nil", func() { _ = y.(yes) })
	fmt.Printf("%T %T\n", box[struct{ n int; E string "t" }]{}, box[interface{ q(loc) }]{})
	fmt.Printf("%T %T\n", box[struct{ lo; error; string }]{}, box[struct{ *hi; loc }]{})
	fmt.Printf("%T %T\n", box[chan (<-chan int)]{}, box[chan<- <-chan int]{})
}

type rec struct {
	n  int
	in *rec
}

func said(s string, v int) int { fmt.Print(s, " "); return v }

// an assignment's two phases: the place's own calls, the value, then the place's nil and bounds checks and the store; the value an
// operation adds to is read after the calls of the value added
func assignOrder() {
	var p *rec
	var s []int
	try("nil field", func() { p.n = said("v", 1) })
	try("nil chain", func() { (&rec{}).in.n = said("v", 1) })
	try("index", func() { s[said("i", 7)] = said("v", 1) })
	try("op index", func() { s[said("i", 7)] += said("v", 1) })
	try("made", func() { s = nil; s[1] = func() int { s = []int{1, 2, 3}; return 6 }(); fmt.Print(s, " ") })
	try("tuple", func() { x := 0; s = nil; x, s[said("i", x)] = said("v", 1), said("w", 2); fmt.Print(x) })
	try("divided", func() { z := 0; s = nil; s[0] = 1 / z })
	try("asserted", func() { var e any = "s"; s = nil; s[4] = e.(int) })
	a, m, n := []int{1}, map[string]int{"a": 1}, 1
	a[0] += func() int { a[0] = 10; return 5 }()
	m["a"] += func() int { m["a"] = 20; return 5 }()
	n += func() int { n = 30; return 5 }()
	fmt.Println(a, m, n)
}

func main() {
	selectElem()
	selectLiteral()
	parenLiteral()
	nilSpread()
	loopVars()
	paramInc()
	nilAssert()
	bigRune()
	typeNames()
	assignOrder()
	fmt.Println(forEver(0))
	fmt.Println(forEver(-1))
	errorsAs()
	litTypes()
	indexValue()
	localNames()
	localIfaces()
	shadowTrue()
	varLines()
	structTag()
	pullRow()
	localAlias()
}

// a loop of no condition (for { }), its true the reader's, which no node of the checker's keys: the view of another literal true
// of the program, an interface's (return true, nil) or a tagless switch's, is none of its own
func forEver(n int) (any, error) {
	switch {
	case n < 0:
		return false, nil
	}
	for {
		if n > 3 {
			return true, nil
		}
		n++
	}
}

// errors.As with a target of an interpreted interface's pointer type (its RT any): goi's own As, not the compiled one's
// AssignableTo, which takes every error as one
type temporary interface{ Temporary() bool }

type tempErr struct{ msg string }

func (e tempErr) Error() string   { return e.msg }
func (e tempErr) Temporary() bool { return true }

type plainErr struct{}

func (plainErr) Error() string { return "plain" }

type multiErr []error

func (m multiErr) Error() string   { return "multi" }
func (m multiErr) Unwrap() []error { return m }

type asErr struct{}

func (asErr) Error() string { return "as" }
func (asErr) As(target any) bool {
	if p, ok := target.(*temporary); ok {
		*p = tempErr{"from As"}
		return true
	}
	return false
}

func errorsAs() {
	var t temporary
	fmt.Println("plain:", errors.As(plainErr{}, &t), t == nil)
	fmt.Println("wrapped:", errors.As(fmt.Errorf("w: %w", tempErr{"wrapped"}), &t), t)
	t = nil
	fmt.Println("multi:", errors.As(multiErr{plainErr{}, nil, tempErr{"in multi"}}, &t), t)
	t = nil
	fmt.Println("own As:", errors.As(asErr{}, &t), t)
	fmt.Println("nil error:", errors.As(nil, &t))
	defer func() { fmt.Println("nil target:", recover()) }()
	var np *temporary
	errors.As(plainErr{}, np)
}

// one literal twice in a statement at two types (a return's values, an assignment's), where the checker keeps no node of the
// statement's form: each occurrence its own node, by its order among the statement's equal literals
func twoTypes() (any, float64, bool, any) {
	return 1, 1, true, true
}

func showTypes(a any, b float64) string { return fmt.Sprintf("%T %T", a, b) }

type mixed struct {
	a any
	b float64
}

func litTypes() {
	a, b, c, d := twoTypes()
	fmt.Printf("%T %T %T %T\n", a, b, c, d)
	var x any
	var y float64
	x, y = 1, 1
	fmt.Printf("%T %T\n", x, y)
	y, x = 2, 2
	fmt.Printf("%T %T\n", x, y)
	fmt.Println(showTypes(1, 1))
	m := mixed{1, 1}
	fmt.Printf("%T %T\n", m.a, m.b)
	var e error
	var q *int
	fmt.Println(e == nil, q == nil)
}

// an element's store whose index and value are one literal at two types (the checker's (set! (aget A I) V) keeps the
// statement's metadata on its aget alone), and the other statements of one literal twice
type putter struct{ v any }

func (p putter) put(x int8) any { return x }

func indexValue() {
	m := map[any]int{}
	m[1] = 1
	m[1] += 1
	mb := map[any]bool{}
	mb[true] = true
	mf := map[float64]int{}
	mf[1] = 1
	var a [2]any
	a[1] = 1
	fs := []float64{0, 0}
	fs[1] = 1
	m8 := map[int8]any{}
	m8[1] = 1
	var h [4]int16
	h[3] = 3
	g := [][2]any{{}, {}}
	g[1][1] = 1
	var p, q [2]any
	p[1], q[0] = 0, 1
	for k, v := range m {
		fmt.Printf("%T %T %d\n", k, v, v)
	}
	for k, v := range mb {
		fmt.Printf("%T %T\n", k, v)
	}
	for k, v := range mf {
		fmt.Printf("%T %T\n", k, v)
	}
	for k, v := range m8 {
		fmt.Printf("%T %T\n", k, v)
	}
	fmt.Printf("%T %T %T %T %T %T %v\n", a[1], fs[1], h[3], g[1][1], p[1], q[0], h)
	ml := map[int8]any{1: 1}
	sl := []any{2: 2}
	for k, v := range ml {
		fmt.Printf("%T %T %T %d\n", k, v, sl[2], len(sl))
	}
	fmt.Printf("%T\n", putter{1}.put(1))
}

// two function-scoped types of one name in one function's blocks: two types, Go's name main.named for both (%T, the failed
// assertion's message), told apart as map keys and by an assertion
func localNames() {
	var a, b any
	{
		type named struct{ n int }
		a = named{1}
	}
	{
		type named struct{ n int }
		b = named{1}
		m := map[any]string{a: "first", b: "second"}
		_, ok := a.(named)
		fmt.Printf("%T %T %v %d %s %s %v\n", a, b, a == b, len(m), m[a], m[b], ok)
		defer func() { fmt.Println("recovered:", recover()) }()
		_ = a.(named)
	}
}

func localIfaces() {
	var x any = 3
	{
		type named interface{ A() int }
		_, ok := x.(named)
		fmt.Println("int as A:", ok)
	}
	{
		type named interface{ String() string }
		_, ok := x.(named)
		var s any = fmt.Stringer(nil)
		_, ok2 := s.(named)
		fmt.Println("int as String:", ok, ok2)
	}
}

// a local spelled as the predeclared name it shadows (true := false, (go/id "true") in the forms): bound and read as a local
func shadowTrue() {
	true := false
	false := !true
	nil := 3
	fmt.Println(true, false, nil, true == false)
	{
		true := "inner"
		fmt.Println(true)
	}
	fmt.Println(true)
}

// one literal in consecutive var lines of two types, the same literal earlier in the function (the lines one let of the
// forms), beside := lines and a var block of typed constants
type small int8

func varLines() {
	var x any
	x = 1
	var v, w any = 1, 1
	var c, d small = 1, 1
	fmt.Printf("%T %T %T %T %T\n", x, v, w, c, d)
	k1, k2 := 1, 1
	var k3, k4 float64 = 1, 1
	k5, k6 := any(1), int8(1)
	fmt.Printf("%T %T %T %T %T %T\n", k1, k2, k3, k4, k5, k6)
	const one = 1
	var (
		a1 int16 = one
		b1 any   = one
		c1 small = 1
		d1       = 1
	)
	fmt.Printf("%T %T %T %T %v\n", a1, b1, c1, d1, a1+int16(c1))
}

// a compiled method of no typed invoker on a receiver of a basic kind (reflect.StructTag.Lookup: reflect.Value.Call, the
// receiver by its kind), beside one of a typed invoker (Get)
type tagged struct {
	A int `db:"a" json:"x"`
}

func structTag() {
	f := reflect.TypeOf(tagged{}).Field(0)
	v, ok := f.Tag.Lookup("db")
	w, ok2 := f.Tag.Lookup("xml")
	fmt.Println(v, ok, w == "", ok2, f.Tag.Get("json"))
}

// iter.Pull and iter.Pull2 on goi's coroutine (a goroutine, two channels): next after the end and after stop, stop before
// next, a panic of seq carried to next, a runtime.Goexit of seq to next's goroutine
func pullRow() {
	count := func(n int) iter.Seq[int] {
		return func(yield func(int) bool) {
			defer fmt.Println("count done", n)
			for i := 0; i < n; i++ {
				if !yield(i) {
					return
				}
			}
		}
	}
	next, stop := iter.Pull(count(2))
	a, okA := next()
	b, okB := next()
	c, okC := next()
	fmt.Println(a, okA, b, okB, c, okC)
	stop()
	next, stop = iter.Pull(count(5))
	next()
	stop()
	d, okD := next()
	fmt.Println("after stop", d, okD)
	next, stop = iter.Pull(count(5))
	stop()
	e, okE := next()
	fmt.Println("stop first", e, okE)
	n2, stop2 := iter.Pull2(func(yield func(string, int) bool) {
		_ = yield("k", 1) && yield("l", 2)
	})
	k, x, ok2 := n2()
	stop2()
	k2, x2, ok3 := n2()
	fmt.Println(k, x, ok2, k2 == "", x2, ok3)
	next, stop = iter.Pull(func(yield func(int) bool) {
		yield(1)
		panic("seq panics")
	})
	next()
	func() {
		defer func() { fmt.Println("recovered", recover()) }()
		next()
	}()
	f, okF := next()
	fmt.Println("after panic", f, okF)
	next, stop = iter.Pull(func(yield func(int) bool) {
		yield(7)
		runtime.Goexit()
	})
	next()
	done := make(chan bool)
	go func() {
		defer func() { done <- true }()
		defer fmt.Println("goexit carried")
		next()
		fmt.Println("never")
	}()
	<-done
	stop()
}

// a function-scoped alias of a basic type spelled as a predeclared type (type int = string): the core spells it as the
// type it denotes, as %T prints it, never as the universe's int
func localAlias() {
	n := 3
	type int = string
	var s int = "an int that is a string"
	fmt.Printf("%T %v %T %v\n", s, s, n, n+len(s))
	{
		type A = float64
		var a A = 1.5
		fmt.Printf("%T %v\n", a, a*2)
	}
	{
		type A = bool
		var a A = true
		fmt.Printf("%T %v\n", a, !a)
	}
}
