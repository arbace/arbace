// rungs-by-hand, shape 4: a struct walked by pointer (../../c/r4_struct.c, the fixture's own code in the shape of the
// Benchmarks Game's binary-trees.c). A struct pointer only used by -> is a Go *node, safe as it stands: Go's pointers need
// no ownership fact. malloc is a composite literal's address, free nothing (the collector): release and its calls are
// left out.
// Expected output: ../../expected/r4_struct.out.
package main

import "fmt"

type node struct {
	l, r *node
	v    int32
}

func makeTree(depth, v int32) *node {
	t := &node{v: v}
	if depth > 0 {
		t.l = makeTree(depth-1, 2*v)
		t.r = makeTree(depth-1, 2*v+1)
	}
	return t
}

func weigh(t *node) int64 {
	w := int64(t.v)
	if t.l != nil {
		w += weigh(t.l)
	}
	if t.r != nil {
		w += 2 * weigh(t.r)
	}
	return w
}

func count(t *node) int32 {
	if t == nil {
		return 0
	}
	return 1 + count(t.l) + count(t.r)
}

func main() {
	keep := makeTree(5, 1)
	for d := int32(0); d <= 4; d++ {
		t := makeTree(d, d+1)
		fmt.Printf("depth %d nodes %d weight %d\n", d, count(t), weigh(t))
	}
	fmt.Printf("kept nodes %d weight %d\n", count(keep), weigh(keep))
}
