# crs23-signals-1223 (doc/core/SPEC.md §44.10), from its reading: SIGUSR1's handler sends SIGUSR1 again at its first run. Without SA_NODEFER the second is held until
# rt_sigreturn: two runs, never nested (deepest 1); with SA_NODEFER it runs inside the first (deepest 2). Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:	mov	x22, #1
	mov	x25, #0x4000000
	bl	install
	cbnz	x0, fail
	bl	fire
	mov	x22, #2
	adrp	x10, runs
	add	x10, x10, :lo12:runs
	ldr	x9, [x10]
	cmp	x9, #2
	b.ne	fail
	mov	x22, #3
	ldr	x9, [x10, #16]
	cmp	x9, #1
	b.ne	fail
	mov	x22, #4
	str	xzr, [x10]
	str	xzr, [x10, #8]
	str	xzr, [x10, #16]
	mov	x25, #0x4000000
	orr	x25, x25, #0x40000000
	bl	install
	cbnz	x0, fail
	bl	fire
	mov	x22, #5
	adrp	x10, runs
	add	x10, x10, :lo12:runs
	ldr	x9, [x10]
	cmp	x9, #2
	b.ne	fail
	mov	x22, #6
	ldr	x9, [x10, #16]
	cmp	x9, #2
	b.ne	fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

install:
	adrp	x1, act
	add	x1, x1, :lo12:act
	adr	x9, handler
	str	x9, [x1]
	str	x25, [x1, #8]
	adr	x9, restorer
	str	x9, [x1, #16]
	str	xzr, [x1, #24]
	mov	x0, #10
	mov	x2, #0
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

handler:
	adrp	x10, runs
	add	x10, x10, :lo12:runs
	ldr	x11, [x10]
	add	x11, x11, #1
	str	x11, [x10]
	ldr	x12, [x10, #8]
	add	x12, x12, #1
	str	x12, [x10, #8]
	ldr	x13, [x10, #16]
	cmp	x12, x13
	b.le	1f
	str	x12, [x10, #16]
1:	cmp	x11, #1
	b.ne	2f
	mov	x8, #172
	svc	#0
	mov	x1, #10
	mov	x8, #129
	svc	#0
	adrp	x10, runs
	add	x10, x10, :lo12:runs
2:	ldr	x12, [x10, #8]
	sub	x12, x12, #1
	str	x12, [x10, #8]
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
runs:	.zero	24
