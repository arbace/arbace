//go:build !amd64 || rsqrtstub

package main

// A stub kernel, to test the recorder where VRSQRTPS cannot run (arm64, or `-tags rsqrtstub`): RSQRT_STUB selects a model of
// the unit, `table12` (the default: the mantissa's top 12 bits index a table of the middle's 1/sqrt cut to 12 bits),
// `interp` (2^8 blocks, a base minus a slope times the low bits >> 15) or `exact` (1/sqrt correctly rounded: no table below 23
// bits, no linear model); the specials as the Intel SDM states RSQRTPS's (a zero an infinity of its sign, a denormal as a zero,
// a negative the default NaN, +inf +0, a NaN quieted). The recorder's negative controls: `table12-den` (table12 with the
// denormals normalized, a negative denormal the default NaN: the rules derived otherwise), `table12-bad` (table12 with one
// input far from the recorded exponents, 0x5a123456, its output's lowest bit flipped: the sweep must find it alone) and
// `table12-nan` (a NaN's payload dropped: the rows must refuse the rules). Not a CPU's record: the header names the kernel.

import (
	"math"
	"os"
)

var stubMode = func() string {
	if s := os.Getenv("RSQRT_STUB"); s != "" {
		return s
	}
	return "table12"
}()

var kernelName = "stub: " + stubMode + " (kernel_stub.go, not a CPU)"

func avxUsable() (bool, string) { return true, "stub: no CPUID" }

func rsqrtBatch(dst, src []uint32, mx uint32) (before, after uint32) {
	for i, x := range src {
		dst[i] = stubRsqrt(x)
	}
	return 0x1f80, 0x1f80
}

func stubRec(par int, m uint32) uint32 {
	f := func(m uint32) float64 { return 1 / math.Sqrt((1+float64(m)/(1<<23))*float64(int(1)<<par)) }
	switch stubMode {
	case "exact":
		return math.Float32bits(float32(f(m)))
	case "interp":
		start := m &^ 0x7fff
		b := math.Float32bits(float32(f(start)))
		e := math.Float32bits(float32(f(start + 0x8000)))
		a := b - e
		return b - uint32((uint64(a)*uint64(m&0x7fff))>>15)
	}
	mid := m&^0x7ff | 0x400
	return math.Float32bits(float32(f(mid))) &^ 0x7ff
}

func stubRsqrt(x uint32) uint32 {
	sign, e, m := x>>31, int(x>>23&0xff), x&0x7fffff
	switch {
	case e == 0xff && m != 0 && stubMode == "table12-nan":
		return x&0x80000000 | 0x7fc00000
	case e == 0xff && m != 0:
		return x | 0x400000
	case e == 0xff && sign == 0:
		return 0
	case e == 0 && m == 0 && sign == 0:
		return 0x7f800000
	case e == 0 && m == 0:
		return 0xff800000
	case e == 0 && stubMode == "table12-den" && sign == 0:
		s := 0
		for m&0x800000 == 0 {
			m <<= 1
			s++
		}
		e, m = 1-s, m&0x7fffff
	case e == 0 && stubMode == "table12-den":
		return 0xffc00000
	case e == 0 && sign == 0:
		return 0x7f800000
	case e == 0:
		return 0xff800000
	case sign == 1:
		return 0xffc00000
	}
	par := (e - 127) & 1
	base := 127 + par
	y := uint32(int64(stubRec(par, m)) - int64((e-base)/2)<<23)
	if stubMode == "table12-bad" && x == 0x5a123456 {
		y ^= 1
	}
	return y
}
