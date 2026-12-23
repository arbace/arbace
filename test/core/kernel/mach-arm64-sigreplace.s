# crs23-signals-1223 (doc/core/SPEC.md §44.10), from its reading: one function installs hand1 (SA_RESTORER, mask SIGUSR2), another installs hand2 and gets the old action back:
# hand1, its flags, its restorer, its mask; a kill runs hand2; the old action installed again from what came back, a kill runs hand1. Then hand1 with
# SA_RESETHAND: a kill runs it, and the action asked after is SIG_DFL; Linux keeps sa_flags as they were (SA_RESETHAND among them,
# kernel/signal.c's get_signal sets only sa_handler). Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:	mov	x22, #1
	bl	one
	cbnz	x0, fail
	mov	x22, #2
	bl	two
	cbnz	x0, fail
	adrp	x10, old
	add	x10, x10, :lo12:old
	mov	x22, #3
	ldr	x9, [x10]
	adr	x11, hand1
	cmp	x9, x11
	b.ne	fail
	mov	x22, #4
	ldr	x9, [x10, #8]
	mov	x11, #0x4000000
	cmp	x9, x11
	b.ne	fail
	mov	x22, #5
	ldr	x9, [x10, #16]
	adr	x11, restorer
	cmp	x9, x11
	b.ne	fail
	mov	x22, #6
	ldr	x9, [x10, #24]
	cmp	x9, #0x800
	b.ne	fail
	mov	x22, #7
	bl	fire
	adrp	x10, mark
	add	x10, x10, :lo12:mark
	ldr	x9, [x10]
	cmp	x9, #2
	b.ne	fail
	mov	x22, #8
	adrp	x1, old
	add	x1, x1, :lo12:old
	mov	x0, #10
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cbnz	x0, fail
	bl	fire
	adrp	x10, mark
	add	x10, x10, :lo12:mark
	ldr	x9, [x10]
	cmp	x9, #1
	b.ne	fail
	mov	x22, #9
	adrp	x1, act
	add	x1, x1, :lo12:act
	mov	x9, #0x4000000
	orr	x9, x9, #0x80000000
	str	x9, [x1, #8]
	mov	x0, #10
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cbnz	x0, fail
	adrp	x10, mark
	add	x10, x10, :lo12:mark
	str	xzr, [x10]
	bl	fire
	adrp	x10, mark
	add	x10, x10, :lo12:mark
	ldr	x9, [x10]
	cmp	x9, #1
	b.ne	fail
	mov	x22, #10
	adrp	x2, old
	add	x2, x2, :lo12:old
	mov	x0, #10
	mov	x1, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cbnz	x0, fail
	adrp	x10, old
	add	x10, x10, :lo12:old
	ldr	x9, [x10]
	cbnz	x9, fail
	mov	x22, #11
	ldr	x9, [x10, #8]
	mov	x11, #0x4000000
	orr	x11, x11, #0x80000000
	cmp	x9, x11
	b.ne	fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

one:
	adrp	x1, act
	add	x1, x1, :lo12:act
	adr	x9, hand1
	str	x9, [x1]
	mov	x9, #0x4000000
	str	x9, [x1, #8]
	adr	x9, restorer
	str	x9, [x1, #16]
	mov	x9, #0x800
	str	x9, [x1, #24]
	mov	x0, #10
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	ret

two:
	adrp	x1, act2
	add	x1, x1, :lo12:act2
	adr	x9, hand2
	str	x9, [x1]
	mov	x9, #0x4000000
	str	x9, [x1, #8]
	adr	x9, restorer
	str	x9, [x1, #16]
	str	xzr, [x1, #24]
	adrp	x2, old
	add	x2, x2, :lo12:old
	mov	x0, #10
	mov	x3, #8
	mov	x8, #134
	svc	#0
	ret

fire:
	mov	x8, #172
	svc	#0
	mov	x1, #10
	mov	x8, #129
	svc	#0
	ret

hand1:	adrp	x10, mark
	add	x10, x10, :lo12:mark
	mov	x9, #1
	str	x9, [x10]
	ret

hand2:	adrp	x10, mark
	add	x10, x10, :lo12:mark
	mov	x9, #2
	str	x9, [x10]
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
act2:	.zero	32
old:	.zero	32
mark:	.zero	8
