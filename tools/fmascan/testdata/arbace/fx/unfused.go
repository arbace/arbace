//go:build unfused

package fx

// Madd's product converted, as tools/fmacheck -w writes it: never fused.
//
//go:noinline
func Madd(a, b, c float64) float64 {
	return float64(a*b) + c
}
