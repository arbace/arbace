// The faults random Go programs found on Arbace's roads (doc/core/SPEC.md §28.13), each reduced to a function: its answer, by
// Go's own toolchain, is go_diff_sample.out. select-elem, select-literal, paren-literal, nil-spread, loop-vars, param-inc,
// nil-assert, big-rune, type-names.
package main

import "fmt"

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
}
