//go:build amd64 && !rsqrtstub

package main

import "fmt"

// The CPU's kernel (kernel_amd64.s).

const kernelName = "amd64: VRSQRTPS ymm (kernel_amd64.s)"

func rsqrt8n(dst, src *uint32, n int, mx uint32) (before, after uint32)
func cpuid(leaf, sub uint32) (a, b, c, d uint32)
func xgetbv0() (lo, hi uint32)

// rsqrtBatch runs VRSQRTPS over src (len a multiple of 8) into dst with MXCSR mx for the call; MXCSR before and after it.
func rsqrtBatch(dst, src []uint32, mx uint32) (before, after uint32) {
	if len(src)%8 != 0 || len(dst) < len(src) {
		panic("rsqrtBatch: a batch of whole vectors")
	}
	if len(src) == 0 {
		return 0, 0
	}
	return rsqrt8n(&dst[0], &src[0], len(src), mx)
}

// avxUsable: CPUID.1:ECX's AVX (bit 28) and OSXSAVE (bit 27), and XCR0's SSE and AVX state (bits 1 and 2) enabled by the OS.
func avxUsable() (bool, string) {
	_, _, c, _ := cpuid(1, 0)
	if c&(1<<27) == 0 {
		return false, fmt.Sprintf("CPUID.1:ECX %#x: no OSXSAVE", c)
	}
	if c&(1<<28) == 0 {
		return false, fmt.Sprintf("CPUID.1:ECX %#x: no AVX", c)
	}
	lo, _ := xgetbv0()
	if lo&6 != 6 {
		return false, fmt.Sprintf("XCR0 %#x: the OS has not enabled the YMM state", lo)
	}
	return true, fmt.Sprintf("CPUID.1:ECX %#x (OSXSAVE, AVX), XCR0 %#x", c, lo)
}
