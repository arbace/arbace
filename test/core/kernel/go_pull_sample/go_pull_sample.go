// iter.Pull over a slice's values: its coroutines are the runtime's functions without a body, for which goi has its own
// (doc/go/GOI-SPEC.md, "Since v1: iter.Pull on goi's coroutine"). goi refused the program until then, and before that the
// evaluator's run crashed on it (doc/core/SPEC.md §28.14). Go's answer is go_pull_sample.out.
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
