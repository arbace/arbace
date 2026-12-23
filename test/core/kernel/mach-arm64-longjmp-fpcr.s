# arm64 on the flat dialect (doc/core/SPEC.md §44.14, §47.13): FPCR over a jump. musl's aarch64 setjmp and longjmp neither save nor restore
# it, so the rounding mode a function left in between set is the landing's: RP (towards plus infinity) before setjmp, RM (towards minus
# infinity) set by the function that leaves. The status is the landing's RMode times 16, plus 1 where -1/3 divided there rounds down
# (0xbfd5555555555556; to nearest and RP give ...55)
# exit: 33
	.text
	.globl	_start
	.type	_start,%function
_start:	mov	x9, #0x400000
	msr	fpcr, x9
	adrp	x0, buf
	add	x0, x0, :lo12:buf
	bl	setjmp
	adrp	x1, times
	add	x1, x1, :lo12:times
	ldr	w2, [x1]
	add	w2, w2, #1
	str	w2, [x1]
	cmp	w2, #1
	b.ne	2f
	bl	mid
	mov	x0, #99			// never come to
	b	3f
2:	mrs	x10, fpcr
	lsr	x10, x10, #22
	and	x10, x10, #3
	fmov	d0, #-1.0
	fmov	d1, #3.0
	fdiv	d2, d0, d1
	fmov	x11, d2
	mov	x12, #0x5556
	movk	x12, #0x5555, lsl #16
	movk	x12, #0x5555, lsl #32
	movk	x12, #0xbfd5, lsl #48
	cmp	x11, x12
	cset	x13, eq
	add	x0, x13, x10, lsl #4
3:	mov	x8, #93
	svc	#0
	brk	#1
	.size	_start, .-_start

	.type	mid,%function
mid:	stp	x29, x30, [sp, #-16]!
	mov	x9, #0x800000
	msr	fpcr, x9
	adrp	x0, buf
	add	x0, x0, :lo12:buf
	mov	w1, #1
	bl	longjmp
	ldp	x29, x30, [sp], #16
	ret
	.size	mid, .-mid

	.type	setjmp,%function
setjmp:	stp	x29, x30, [x0, #80]
	mov	x2, sp
	str	x2, [x0, #104]
	mov	x0, #0
	ret
	.size	setjmp, .-setjmp

	.type	longjmp,%function
longjmp:	ldp	x29, x30, [x0, #80]
	ldr	x2, [x0, #104]
	mov	sp, x2
	mov	w0, w1
	ret				// not br, as musl's: that is handed every register
	.size	longjmp, .-longjmp

	.bss
	.p2align 3
buf:	.zero	176
times:	.zero	4
