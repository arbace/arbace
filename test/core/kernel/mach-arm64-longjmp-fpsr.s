# arm64 on the flat dialect (doc/core/SPEC.md §44.14): FPSR over a jump: longjmp does not restore it, so the exceptions a function left in between raised are there at the
# landing (DZC 2 and IOC 1), and a read of it made in that function (DZC alone, in x9) is used by the landing and by nothing else.
# exit: 35
	.text
	.globl	_start
	.type	_start,%function
_start:	adrp	x0, buf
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
	mov	x0, #99			// never come to; no reader of x9
	b	3f
2:	mrs	x10, fpsr
	add	x0, x10, x9, lsl #4
3:	mov	x8, #93
	svc	#0
	brk	#1
	.size	_start, .-_start

	.type	mid,%function
mid:	stp	x29, x30, [sp, #-16]!
	fmov	d0, #1.0
	fmov	d1, xzr
	fdiv	d2, d0, d1
	mrs	x9, fpsr
	fdiv	d2, d1, d1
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
	ret				// not br, as musl's: that is handed every register, and x9 would be read there
	.size	longjmp, .-longjmp

	.bss
	.p2align 3
buf:	.zero	176
times:	.zero	4
