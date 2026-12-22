// The sample of the refusals by name (doc/core/SPEC.md §28.11): functions whose spellings the unit cannot tell apart, which
// the evaluator leaves to goi, logged with their class (refused.txt), the program's output goi's.
package main

import "fmt"

// A local type in a nested block shadows the generic function's own type parameter T: "T" names both.
func Shadow[T any](x T) string {
	s := fmt.Sprintf("%T", x)
	{
		type T int
		var y T = 5
		y++
		s += fmt.Sprintf(" %T %v", y, y)
	}
	return s
}

// A type parameter named as a predeclared type: "int" names it and len's result.
func Count[int any](xs []int) string {
	n := len(xs)
	return fmt.Sprintf("%T %v", n, n)
}

// A type parameter named error beside fmt.Errorf's result: "error" names both.
func Fails[error any](x error) string {
	e := fmt.Errorf("e%d", 1)
	return fmt.Sprint(x, " ", e)
}

var order []string

func note(s string) int {
	order = append(order, s)
	return len(order)
}

// Two blank variables of one spec on one line, and two blank specs of a group on one line: name and line do not tell
// their values apart (goi's trees say no column), goi's.
var _, _ = note("a"), note("b")

var (_ = note("c"); _ = note("d"))

var x, y = note("e"), note("f")

const down = 2

// An array literal's key a local constant of the package's constant's name: the evaluator takes only the package's,
// so the function is goi's.
func shadowKey() [3]uint8 {
	const down = 0
	return [3]uint8{down: 9}
}

// Two function literals of one line, each a variable a of no read of another type: name and line do not tell their types
// apart, goi's (the review's rfh), in an initializer and in a function.
type pair struct{ f, g func() uint16 }

var inits = pair{func() uint16 { var a [9]uint16; a[8] = 1; return 8 }, func() uint16 { var a [2]uint16; a[1] = 5; return 1 }}

func inFunc() pair {
	return pair{func() uint16 { var a [9]uint16; a[8] = 1; return 8 }, func() uint16 { var a [2]uint16; a[1] = 5; return 1 }}
}

func main() {
	fmt.Println(order, x, y)
	fmt.Println(picked, pick([]uint16{3}, 0))
	fmt.Println(shadowKey(), [3]uint8{down: 8})
	fs := inFunc()
	fmt.Println(inits.f(), inits.g(), fs.f(), fs.g())
	fmt.Println(Shadow(int64(7)))
	fmt.Println(Shadow(int8(7)))
	fmt.Println(Count([]int8{1, 2}))
	fmt.Println(Fails(2.5))
}
