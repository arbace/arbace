// A program whose run reaches a function of its own without a body, as one written in assembly has: no forms to
// interpret, by design (test/goi/divergences.edn's :foreign-code). goi ends it at the call, unsupported, status 125, and
// so must the evaluator's run, its main the evaluator's (doc/core/SPEC.md §28.14). Go's own toolchain builds no such
// program without the assembly, so there is no answer of Go's beside it.
package main

import "fmt"

func elsewhere(n int) int

func main() {
	fmt.Println("before")
	fmt.Println(elsewhere(3))
}
