# crs23-fpcr-1223 (doc/core/SPEC.md §47.13): every operation that rounds in each of FPCR's four rounding modes, set by MSR and read back:
# fdiv, fadd, fsub, fmul, fsqrt, fmadd, fnmul of D, fdiv of S, scvtf and ucvtf, scvtf of fixed point, fcvt of D to S, frintx and frinti,
# and fcvtzs and frintn, which keep their own mode. A line for each mode, the hash of its results; then nearest again
# exit: 0
# stdout: "c9ab54fb804d9a95\nd863cd23f4e03bb5\na88c3f63e80ae029\n386db82e754e71e6\n"
	.text
	.globl	_start
_start:	adrp	x20, modes
	add	x20, x20, :lo12:modes
	mov	x21, #4
	adrp	x22, k
	add	x22, x22, :lo12:k
next:	ldr	x9, [x20], #8
	msr	fpcr, x9
	mov	x19, #0x2325
	movk	x19, #0xcbf2, lsl #16
	movk	x19, #0x9ce4, lsl #32
	movk	x19, #0x8422, lsl #48
	mrs	x9, fpcr
	bl	mix
	ldp	d0, d1, [x22]			// 1, 3
	ldp	d2, d3, [x22, #16]		// -1, 2^-60
	ldp	d4, d5, [x22, #32]		// 2, 2.5
	ldp	d6, d7, [x22, #48]		// -2.5, 1.5
	fdiv	d16, d0, d1
	fmov	x9, d16
	bl	mix
	fdiv	d17, d2, d1
	fmov	x9, d17
	bl	mix
	fadd	d18, d0, d3
	fmov	x9, d18
	bl	mix
	fsub	d18, d2, d3
	fmov	x9, d18
	bl	mix
	fmul	d18, d16, d16
	fmov	x9, d18
	bl	mix
	fsqrt	d18, d4
	fmov	x9, d18
	bl	mix
	fmadd	d18, d16, d17, d0
	fmov	x9, d18
	bl	mix
	fnmul	d18, d16, d1
	fmov	x9, d18
	bl	mix
	fcvt	s18, d16
	fmov	w9, s18
	bl	mix
	fcvt	s0, d0
	fcvt	s1, d1
	fdiv	s18, s0, s1
	fmov	w9, s18
	bl	mix
	mov	x10, #1
	movk	x10, #0x20, lsl #48
	scvtf	d18, x10
	fmov	x9, d18
	bl	mix
	neg	x11, x10
	scvtf	s18, x11
	fmov	w9, s18
	bl	mix
	mov	w10, #-1
	ucvtf	s18, w10
	fmov	w9, s18
	bl	mix
	mov	x10, #1
	movk	x10, #0x20, lsl #48
	scvtf	d18, x10, #3
	fmov	x9, d18
	bl	mix
	frintx	d18, d5
	fmov	x9, d18
	bl	mix
	frinti	d18, d6
	fmov	x9, d18
	bl	mix
	frinti	d18, d7
	fmov	x9, d18
	bl	mix
	frintn	d18, d5
	fmov	x9, d18
	bl	mix
	fcvtzs	x9, d6
	bl	mix
	bl	hex
	subs	x21, x21, #1
	b.ne	next
	msr	fpcr, xzr
	mov	x0, #0
	mov	x8, #93
	svc	#0

mix:	eor	x19, x19, x9			// FNV-1a over the word
	mov	x9, #0x1b3
	movk	x9, #0x100, lsl #32
	mul	x19, x19, x9
	ret

hex:	adrp	x1, line
	add	x1, x1, :lo12:line
	mov	x10, #15
1:	and	x11, x19, #15
	cmp	x11, #10
	add	x12, x11, #48
	add	x13, x11, #87
	csel	x12, x12, x13, lo
	strb	w12, [x1, x10]
	lsr	x19, x19, #4
	subs	x10, x10, #1
	b.pl	1b
	mov	x0, #1
	mov	x2, #17
	mov	x8, #64
	svc	#0
	ret

	.data
	.p2align	3
modes:	.dword	0, 0x400000, 0x800000, 0xc00000
k:	.dword	0x3ff0000000000000, 0x4008000000000000, 0xbff0000000000000, 0x3c30000000000000
	.dword	0x4000000000000000, 0x4004000000000000, 0xc004000000000000, 0x3ff8000000000000
line:	.ascii	"0000000000000000\n"
