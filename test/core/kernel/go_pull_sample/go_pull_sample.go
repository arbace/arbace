// A program whose run reaches a function without a body, iter.Pull's coroutines (the runtime's: go/arbace/gotable.edn's
// :bodyless): goi ends it, unsupported, status 125, and so must the evaluator's run, its main the evaluator's
// (go-ordinary-1225, doc/core/SPEC.md §28.14). Go's own answer: before, then 1, 2 and 3.
package main

import (
	"fmt"
	"iter"
	"slices"
)

func main() {
	fmt.Println("before")
	next, stop := iter.Pull(slices.Values([]int{1, 2, 3}))
	defer stop()
	for {
		v, ok := next()
		if !ok {
			break
		}
		fmt.Println(v)
	}
}
