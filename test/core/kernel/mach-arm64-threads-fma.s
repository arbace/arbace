# mach-thread-controls-1226 (doc/core/SPEC.md §44.11): a call within an instruction between a pair. Each fmadd is a call of the program's own
# function in the lowered text (mach$fma64), where ci may let the other thread run; a child stores to the reserved word by a plain store in a loop of no
# call, so a store-conditional must fail when the child has run since its load-reserved. 4,000 pairs with 64 fmadd between each: 256,000 calls, ci's
# 20,000 of them many times over. The word read again before the store-conditional says whether the child has stored: such a pair must not pass. The
# exit status is 1 when one did; no order of the threads changes the right answer. d0 is stored at the end, so that no fmadd is left out.
# exit: 0
	.text
	.globl	_start
_start:	mov	x0, #0x0f00
	movk	x0, #0x5, lsl #16	// CLONE_VM|FS|FILES|SIGHAND|THREAD|SYSVSEM
	adrp	x1, stktop
	add	x1, x1, :lo12:stktop
	mov	x2, #0
	mov	x3, #0
	mov	x4, #0
	mov	x8, #220
	svc	#0
	adrp	x23, shared
	add	x23, x23, :lo12:shared
	mov	x20, #4000
	fmov	d0, #1.0
	fmov	d1, #1.0
	fmov	d2, #1.0
	mov	x13, #0
	cbz	x0, child
3:	ldaxr	x9, [x23]
	.rept	64
	fmadd	d0, d1, d2, d0
	.endr
	ldr	x10, [x23]
	stlxr	w11, x9, [x23]
	cbnz	w11, 2f
	cmp	x10, x9
	b.eq	2f
	mov	x13, #1
2:	subs	x20, x20, #1
	b.ne	3b
	adrp	x1, sum
	str	d0, [x1, :lo12:sum]
	mov	x0, x13
	mov	x8, #94
	svc	#0
child:	add	x13, x13, #1
	str	x13, [x23]
	b	child

	.bss
	.p2align	4
shared:	.zero	8
sum:	.zero	8
stk:	.zero	16384
stktop:
