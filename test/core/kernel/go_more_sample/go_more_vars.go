// The second file of go_more_sample (doc/core/SPEC.md §28.11): package variables' initializers matched to the unit's
// regions by file, line and name. A var group's specs each its own line; a blank variable at the line of the first
// file's last (var _ = note("main")), which the line and the name alone do not tell apart.
package main

import "fmt"

var order []string

func note(s string) int {
	order = append(order, s)
	return len(order)
}

var gFirst = 7

var (
	gSecond         = gFirst * 3
	gThird, gFourth = 5, "four"
)

func init() {
	fmt.Println(order, gFirst, gSecond, gThird, gFourth)
}
// an index of a type parameter of no core type, read and written (typeparam/index2)
func third[T interface{ string | []byte }](x T) byte { return x[2] }

func fourth[T interface{ []int64 | [5]int64 }](x T) int64 {
	x[2] = 5
	return x[2] + x[3]
}

func init() {
	fmt.Println(third("abcd"), third([]byte("xyzw")), fourth([]int64{1, 2, 3, 4}), fourth([5]int64{1, 2, 3, 4, 5}))
}

// an array literal's keys spelled as the package's constants (typeparam/graph's [10]int{north: 11})
const (
	up = iota + 1
	down
)

var steps = [4]int{down: 20, up: 10}

func init() { fmt.Println(steps, [3]string{down: "d"}) }

// (lines kept so that the blank variable below is at the first file's last line)
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
//
var _ = note("vars")
