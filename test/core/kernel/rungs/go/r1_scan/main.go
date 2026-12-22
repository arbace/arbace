// rungs-by-hand, shape 1: a scan over an array with a length (../../c/r1_scan.c, the fixture's own code in the shape of
// CompCert's bisect.c:44 sturm and :319 test_matrix). The length is the slices': every caller passes arrays of n elements
// or more and n, so the call passes a[:n] and the callee ranges over c.
// Expected output: ../../expected/r1_scan.out.
package main

import "fmt"

// below counts the running quotients that fall below zero.
func below(c, b, w []float64, x float64) int {
	k := 0
	q := 1.0
	for i, ci := range c {
		if q != 0.0 {
			q = (ci - x) - w[i]/q
		} else {
			q = (ci - x) - float64(b[i]*4.0)
		}
		if q < 0 {
			k++
		}
	}
	return k
}

func diag(c, b []float64) {
	for i := range c {
		b[i] = float64(i) * 0.5
		c[i] = float64(i+1) * float64(i+2)
	}
}

func main() {
	const n = 12
	var c, b, w [n]float64

	diag(c[:], b[:])
	for i := range n {
		w[i] = b[i] * b[i]
	}
	for j := 0; j <= 8; j++ {
		x := float64(float64(j)*20.0) - 1.0
		fmt.Printf("below(%d) = %d\n", j, below(c[:], b[:], w[:], x))
	}
	// a prefix: the length is the caller's, smaller than the arrays
	fmt.Printf("below prefix 5 = %d\n", below(c[:5], b[:5], w[:5], 30.0))
	fmt.Printf("c[%d] %.1f b[%d] %.1f\n", n-1, c[n-1], n-1, b[n-1])
}
