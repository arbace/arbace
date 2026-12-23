# arm64 on the flat dialect (doc/core/SPEC.md §47.13), from crs23-fpcr-1223's reading (a1385c6942cfa0184): 29 single results in a mode, by the
# Arm ARM: the sign of a zero, overflow, a denormal, one rounding; the status is the first that differs, else 0
# exit: 0
	.text
	.globl _start
_start:
	mov x22, #1
	mov x9, #0x800000
	msr fpcr, x9
	ldr x9, =0x3ff0000000000000
	fmov d1, x9
	ldr x9, =0x3ff0000000000000
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fsub d0, d1, d2
	fmov x9, d0
	ldr x10, =0x8000000000000000
	cmp x9, x10
	b.ne fail
	mov x22, #2
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =0x3ff0000000000000
	fmov d1, x9
	ldr x9, =0x3ff0000000000000
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fsub d0, d1, d2
	fmov x9, d0
	ldr x10, =0
	cmp x9, x10
	b.ne fail
	mov x22, #3
	mov x9, #0xc00000
	msr fpcr, x9
	ldr x9, =0x3ff0000000000000
	fmov d1, x9
	ldr x9, =0x3ff0000000000000
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fsub d0, d1, d2
	fmov x9, d0
	ldr x10, =0
	cmp x9, x10
	b.ne fail
	mov x22, #4
	mov x9, #0x800000
	msr fpcr, x9
	ldr x9, =0
	fmov d1, x9
	ldr x9, =0x8000000000000000
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fadd d0, d1, d2
	fmov x9, d0
	ldr x10, =0x8000000000000000
	cmp x9, x10
	b.ne fail
	mov x22, #5
	mov x9, #0x800000
	msr fpcr, x9
	ldr x9, =0x3ff0000000000000
	fmov d1, x9
	ldr x9, =0x3ff0000000000000
	fmov d2, x9
	ldr x9, =0xbff0000000000000
	fmov d3, x9
	fmadd d0, d1, d2, d3
	fmov x9, d0
	ldr x10, =0x8000000000000000
	cmp x9, x10
	b.ne fail
	mov x22, #6
	mov x9, #0x800000
	msr fpcr, x9
	ldr x9, =0x3ff0000000000000
	fmov d1, x9
	ldr x9, =0x3ff0000000000000
	fmov d2, x9
	ldr x9, =0x3ff0000000000000
	fmov d3, x9
	fmsub d0, d1, d2, d3
	fmov x9, d0
	ldr x10, =0x8000000000000000
	cmp x9, x10
	b.ne fail
	mov x22, #7
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =0x3ff0000000000001
	fmov d1, x9
	ldr x9, =0x3ff0000000000001
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fnmul d0, d1, d2
	fmov x9, d0
	ldr x10, =0xbff0000000000003
	cmp x9, x10
	b.ne fail
	mov x22, #8
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =0x3ff0000000000001
	fmov d1, x9
	ldr x9, =0x3ff0000000000001
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fmsub d0, d1, d2, d3
	fmov x9, d0
	ldr x10, =0xbff0000000000002
	cmp x9, x10
	b.ne fail
	mov x22, #9
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =0x3ff0000000000001
	fmov d1, x9
	ldr x9, =0x3ff0000000000001
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fnmsub d0, d1, d2, d3
	fmov x9, d0
	ldr x10, =0x3ff0000000000003
	cmp x9, x10
	b.ne fail
	mov x22, #10
	mov x9, #0x800000
	msr fpcr, x9
	ldr x9, =0x3ff0000000000001
	fmov d1, x9
	ldr x9, =0x3ff0000000000001
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fnmadd d0, d1, d2, d3
	fmov x9, d0
	ldr x10, =0xbff0000000000003
	cmp x9, x10
	b.ne fail
	mov x22, #11
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =1
	fmov d1, x9
	ldr x9, =0x3fe0000000000000
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fmul d0, d1, d2
	fmov x9, d0
	ldr x10, =1
	cmp x9, x10
	b.ne fail
	mov x22, #12
	mov x9, #0
	msr fpcr, x9
	ldr x9, =1
	fmov d1, x9
	ldr x9, =0x3fe0000000000000
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fmul d0, d1, d2
	fmov x9, d0
	ldr x10, =0
	cmp x9, x10
	b.ne fail
	mov x22, #13
	mov x9, #0x800000
	msr fpcr, x9
	ldr x9, =1
	fmov d1, x9
	ldr x9, =0xbfe0000000000000
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fmul d0, d1, d2
	fmov x9, d0
	ldr x10, =0x8000000000000001
	cmp x9, x10
	b.ne fail
	mov x22, #14
	mov x9, #0xc00000
	msr fpcr, x9
	ldr x9, =0x7e37e43c8800759c
	fmov d1, x9
	ldr x9, =0
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fcvt s0, d1
	fmov w9, s0
	ldr x10, =0x7f7fffff
	cmp x9, x10
	b.ne fail
	mov x22, #15
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =0x7e37e43c8800759c
	fmov d1, x9
	ldr x9, =0
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fcvt s0, d1
	fmov w9, s0
	ldr x10, =0x7f800000
	cmp x9, x10
	b.ne fail
	mov x22, #16
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =0xfe37e43c8800759c
	fmov d1, x9
	ldr x9, =0
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fcvt s0, d1
	fmov w9, s0
	ldr x10, =0xff7fffff
	cmp x9, x10
	b.ne fail
	mov x22, #17
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =0x0010000000000000
	fmov d1, x9
	ldr x9, =0
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fcvt s0, d1
	fmov w9, s0
	ldr x10, =1
	cmp x9, x10
	b.ne fail
	mov x22, #18
	mov x9, #0x800000
	msr fpcr, x9
	ldr x9, =0x8010000000000000
	fmov d1, x9
	ldr x9, =0
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	fcvt s0, d1
	fmov w9, s0
	ldr x10, =0x80000001
	cmp x9, x10
	b.ne fail
	mov x22, #19
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =0x3fd0000000000000
	fmov d1, x9
	ldr x9, =0
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	frinti d0, d1
	fmov x9, d0
	ldr x10, =0x3ff0000000000000
	cmp x9, x10
	b.ne fail
	mov x22, #20
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =0xbfd0000000000000
	fmov d1, x9
	ldr x9, =0
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	frinti d0, d1
	fmov x9, d0
	ldr x10, =0x8000000000000000
	cmp x9, x10
	b.ne fail
	mov x22, #21
	mov x9, #0x800000
	msr fpcr, x9
	ldr x9, =0xbfd0000000000000
	fmov d1, x9
	ldr x9, =0
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	frintx d0, d1
	fmov x9, d0
	ldr x10, =0xbff0000000000000
	cmp x9, x10
	b.ne fail
	mov x22, #22
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =0x4004000000000000
	fmov d1, x9
	ldr x9, =0
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	frintn d0, d1
	fmov x9, d0
	ldr x10, =0x4000000000000000
	cmp x9, x10
	b.ne fail
	mov x22, #23
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =0x4004000000000000
	fmov d1, x9
	ldr x9, =0
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	frinta d0, d1
	fmov x9, d0
	ldr x10, =0x4008000000000000
	cmp x9, x10
	b.ne fail
	mov x22, #24
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =0x4004000000000000
	fmov d1, x9
	ldr x9, =0
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	frintm d0, d1
	fmov x9, d0
	ldr x10, =0x4000000000000000
	cmp x9, x10
	b.ne fail
	mov x22, #25
	mov x9, #0x800000
	msr fpcr, x9
	ldr x9, =0x4004000000000000
	fmov d1, x9
	ldr x9, =0
	fmov d2, x9
	ldr x9, =0
	fmov d3, x9
	frintp d0, d1
	fmov x9, d0
	ldr x10, =0x4008000000000000
	cmp x9, x10
	b.ne fail
	mov x22, #40
	mov x9, #0x400000
	msr fpcr, x9
	mov x11, #-1
	ucvtf s0, x11
	fmov w9, s0
	mov w10, #0x5f800000
	cmp w9, w10
	b.ne fail
	mov x22, #41
	mov x9, #0xc00000
	msr fpcr, x9
	ucvtf s0, x11
	fmov w9, s0
	mov w10, #0xffff
	movk w10, #0x5f7f, lsl #16
	cmp w9, w10
	b.ne fail
	mov x22, #42
	mov x9, #0x400000
	msr fpcr, x9
	ldr x9, =0x4004000000000000
	fmov d1, x9
	fcvtzs x9, d1
	cmp x9, #2
	b.ne fail
	fcvtms x9, d1
	cmp x9, #2
	b.ne fail
	fcvtas x9, d1
	cmp x9, #3
	b.ne fail
	mov x22, #43
	mov x9, #0x800000
	msr fpcr, x9
	mov x9, #0
	scvtf d0, x9
	fmov x9, d0
	cbnz x9, fail
	mov x22, #0
fail:	mov x0, x22
	mov x8, #93
	svc #0
	.ltorg
