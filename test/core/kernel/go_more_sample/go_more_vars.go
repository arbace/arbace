// The gSecond file of go_more_sample (doc/core/SPEC.md §28.11): package variables' initializers matched to the unit's
// regions by file, line and name. A var group's specs each its own line; a blank variable at the line of the gFirst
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
// (lines kept so that the blank variable below is at the gFirst file's last line)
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
