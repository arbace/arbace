//go:build !unfused

package fx

// Madd's product is fused on arm64 and at GOAMD64=v3: a site the check fails on.
//
//go:noinline
func Madd(a, b, c float64) float64 {
	return a*b + c
}
