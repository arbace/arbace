package fx

import "math"

// Exact is the explicit call, fused where the language asks for fma: allowed.
//
//go:noinline
func Exact(a, b, c float64) float64 {
	return math.FMA(a, b, c)
}
