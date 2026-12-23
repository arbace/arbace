# arm64 on the flat dialect (doc/core/SPEC.md §47.13), from crs23-fpcr-1223's reading (a1385c6942cfa0184): a handler starts in the interrupted
# program's mode (Linux leaves FPCR alone on entry), changes its own, not the frame's: the program goes on in its own; read in the frame
# and in FPCR. The status 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:	mov	x22, #1
	adrp	x1, act
	add	x1, x1, :lo12:act
	adr	x9, handler
	str	x9, [x1]
	movz	x9, #0x400, lsl #16
	movk	x9, #4
	str	x9, [x1, #8]
	adr	x9, restorer
	str	x9, [x1, #16]
	str	xzr, [x1, #24]
	mov	x0, #10
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cbnz	x0, fail
	mov	x9, #0x400000
	msr	fpcr, x9
	mov	x22, #2
	mov	x8, #172
	svc	#0
	mov	x1, #10
	mov	x8, #129
	svc	#0
	adrp	x20, saw
	add	x20, x20, :lo12:saw
	ldr	x9, [x20]		// 2: the handler's mode at first, by its arithmetic
	cmp	x9, #1
	b.ne	fail
	mov	x22, #3			// 3: after its own MSR
	ldr	x9, [x20, #8]
	cbnz	x9, fail
	mov	x22, #4			// 4: the frame's word
	ldr	x9, [x20, #16]
	cmp	x9, #0x400000
	b.ne	fail
	mov	x22, #5			// 5: the program's after
	bl	probe
	cmp	x0, #1
	b.ne	fail
	mrs	x9, fpcr
	cmp	x9, #0x400000
	b.ne	fail
	mov	x22, #0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0
handler:	stp	x29, x30, [sp, #-32]!
	stp	x20, x2, [sp, #16]
	adrp	x20, saw
	add	x20, x20, :lo12:saw
	bl	probe
	str	x0, [x20]
	mov	x9, #0xc00000
	msr	fpcr, x9
	bl	probe
	str	x0, [x20, #8]
	ldr	x2, [sp, #24]
	ldr	w9, [x2, #476]
	str	x9, [x20, #16]
	ldp	x20, x2, [sp, #16]
	ldp	x29, x30, [sp], #32
	ret
restorer:	mov	x8, #139
	svc	#0

// what 1/5 and -1/5 round to: bit 0, the first ends in 9a; bit 1, the second does: nearest 3, up 1, down 2, towards zero 0
	.type	probe,%function
probe:	fmov	d0, #1.0
	fmov	d1, #5.0
	fdiv	d2, d0, d1
	fmov	x9, d2
	and	x9, x9, #1
	fneg	d0, d0
	fdiv	d2, d0, d1
	fmov	x10, d2
	and	x10, x10, #1
	eor	x9, x9, #1
	eor	x10, x10, #1
	orr	x0, x9, x10, lsl #1
	ret
	.size	probe, .-probe

	.data
	.p2align 3
act:	.zero	32
saw:	.dword	9, 9, 9
