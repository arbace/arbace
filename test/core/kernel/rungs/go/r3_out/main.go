// rungs-by-hand, shape 3: out-parameters (../../c/r3_out.c, the fixture's own code in the shapes of CompCert's bisect.c:34
// dallocvector, :181 dbisect and musl's frexp.c:4).
// alloc_vec's v and scan's bound and count: written before read on every path, every caller passing &x of a local:
// results. scan's x, passed as &s[-1]: the callee indexes x[k-1] and the caller passes s. halvings' e, read before it is
// written and unwritten for a NaN: a *int32. A product feeding a sum is converted, float64(x*y) + z, as cgo prints it
// (`rounded`, arbace/kernel/cgo.ae), so that arm64's gc does not fuse it.
// Expected output: ../../expected/r3_out.out.
package main

import (
	"fmt"
	"math"
)

func allocVec(n int) []float64 {
	return make([]float64, n)
}

// scan writes x[m1-1:m2] (C's 1-based x[m1..m2]) and returns bound and count.
func scan(c []float64, m1, m2 int, x []float64) (bound float64, count int32) {
	n := len(c)
	lo, hi := c[0], c[0]
	for _, ci := range c[1:] {
		if ci < lo {
			lo = ci
		}
		if ci > hi {
			hi = ci
		}
	}
	bound = (hi - lo) / float64(n)
	for k := m1; k <= m2; k++ {
		x[k-1] = c[k-1] - bound
		for x[k-1] < lo {
			x[k-1] += bound
			count++
		}
	}
	return bound, count
}

func halvings(x float64, e *int32) int32 {
	if x != x {
		return -1
	}
	for x >= 2.0 {
		x /= 2.0
		*e++
	}
	return 0
}

func main() {
	n := 8

	c := allocVec(n)
	s := allocVec(n)
	for i := range c {
		c[i] = float64(float64(i*37%11)*1.5) - 3.0
	}
	bound, k := scan(c, 1, n, s)
	for i := range n {
		fmt.Printf("%d %.4f %.4f\n", i, c[i], s[i])
	}
	fmt.Printf("bound %.4f count %d\n", bound, k)

	e := int32(0)
	r := halvings(10.0, &e)
	fmt.Printf("halvings(10) %d e %d\n", r, e)
	e = 5
	r = halvings(math.NaN(), &e)
	fmt.Printf("halvings(nan) %d e %d\n", r, e)
	r = halvings(1.0, &e)
	fmt.Printf("halvings(1) %d e %d\n", r, e)
}
