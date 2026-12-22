// rungs-by-hand, shape 5: a swap of two pointers that may be equal (../../c/r5_swap.c; pass2-sample.c:22 swap, :42
// swapped; pairs, the fixture's: the shape of CompCert's qsort.c:16).
// Go's *int32 may alias: &base[i] and &base[j] (one element when i == j) and &x twice are safe Go as they stand, so the
// call sites keep C's shape; the only fact needed is that each pointee is a Go value (a local, an element of a Go slice).
// Expected output: ../../expected/r5_swap.out.
package main

import (
	"fmt"
	"strings"
)

func swap(a, b *int32) {
	t := *a
	*a = *b
	*b = t
}

func second(p []int32) int32 { return p[1] }

func swapped(n int32) int32 {
	a, b := n, n*2+1
	swap(&a, &b)
	c := [2]int32{a, b}
	return a*1000 + second(c[:])
}

func pairs(base []int32) {
	n := len(base)
	for i := 0; i < n; i++ {
		for j := n - 1; j >= i; j-- {
			swap(&base[i], &base[j])
		}
	}
}

func show(v []int32) {
	s := make([]string, len(v))
	for i, x := range v {
		s[i] = fmt.Sprint(x)
	}
	fmt.Println(strings.Join(s, " "))
}

func main() {
	v := [7]int32{5, 3, 9, 1, 0, 7, 2}
	x := int32(4)
	fmt.Printf("swapped %d\n", swapped(4))
	swap(&x, &x) // one object twice: C swaps it with itself
	fmt.Printf("self %d\n", x)
	pairs(v[:])
	show(v[:])
	pairs(v[2:5]) // a window of the array
	show(v[:])
}
