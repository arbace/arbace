# crs23-clone-1223's merge with crs23-signals-1223 (doc/core/SPEC.md §44.11, item 1): LDXR takes a word's reservation, a kill to the program
# itself runs a handler that takes the same word's by its own LDXR and returns. Linux's exception return (rt_sigreturn's) clears the exclusive
# monitor, so the STXR after the kill fails (1), and the handler ran. Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:	mov	x22, #1
	adrp	x1, act
	add	x1, x1, :lo12:act
	adr	x9, handler
	str	x9, [x1]
	movz	x9, #0x400, lsl #16
	str	x9, [x1, #8]
	adr	x9, restorer
	str	x9, [x1, #16]
	mov	x0, #10
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cbnz	x0, fail
	mov	x22, #2
	mov	x8, #172
	svc	#0
	mov	x24, x0
	adrp	x5, word
	add	x5, x5, :lo12:word
	ldxr	x6, [x5]
	mov	x0, x24
	mov	x1, #10
	mov	x8, #129
	svc	#0
	cbnz	x0, fail
	mov	x22, #3
	add	x6, x6, #1
	stxr	w7, x6, [x5]
	cmp	w7, #1
	b.ne	fail
	mov	x22, #4
	adrp	x10, ran
	add	x10, x10, :lo12:ran
	ldr	x9, [x10]
	cmp	x9, #1
	b.ne	fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

handler:
	adrp	x10, ran
	add	x10, x10, :lo12:ran
	mov	x9, #1
	str	x9, [x10]
	adrp	x10, word
	add	x10, x10, :lo12:word
	ldxr	x11, [x10]
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
ran:	.zero	8
	.p2align 12
word:	.zero	8
