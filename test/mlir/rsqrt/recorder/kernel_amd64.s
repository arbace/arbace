// The recorder's kernels (queue 633, 633-D22 (a); main.go): the CPU's VRSQRTPS on Y registers, eight lanes at a time, with
// MXCSR set for the call and read around it; CPUID and XGETBV for the AVX check.

//go:build amd64 && !rsqrtstub

#include "textflag.h"

// func rsqrt8n(dst, src *uint32, n int, mx uint32) (before, after uint32)
// n/8 vectors: VMOVUPS from src, VRSQRTPS, VMOVUPS to dst; MXCSR as found stored in before, mx loaded, MXCSR after the last
// VRSQRTPS stored in after, then the MXCSR found loaded again.
TEXT ·rsqrt8n(SB), NOSPLIT, $0-40
	MOVQ	dst+0(FP), DI
	MOVQ	src+8(FP), SI
	MOVQ	n+16(FP), CX
	STMXCSR	before+32(FP)
	LDMXCSR	mx+24(FP)
	SHRQ	$3, CX
	JZ	done
loop:
	VMOVUPS	(SI), Y0
	VRSQRTPS	Y0, Y1
	VMOVUPS	Y1, (DI)
	ADDQ	$32, SI
	ADDQ	$32, DI
	DECQ	CX
	JNZ	loop
done:
	STMXCSR	after+36(FP)
	VZEROUPPER
	LDMXCSR	before+32(FP)
	RET

// func cpuid(leaf, sub uint32) (a, b, c, d uint32)
TEXT ·cpuid(SB), NOSPLIT, $0-24
	MOVL	leaf+0(FP), AX
	MOVL	sub+4(FP), CX
	CPUID
	MOVL	AX, a+8(FP)
	MOVL	BX, b+12(FP)
	MOVL	CX, c+16(FP)
	MOVL	DX, d+20(FP)
	RET

// func xgetbv0() (lo, hi uint32)
TEXT ·xgetbv0(SB), NOSPLIT, $0-8
	MOVL	$0, CX
	XGETBV
	MOVL	AX, lo+0(FP)
	MOVL	DX, hi+4(FP)
	RET
