# arm64 on the flat dialect (doc/core/SPEC.md §44.10, §46.9; CRS23 mach-real-amd64, a review's finding of 12-23, its row): a handler asks
# rt_sigpending into its frame's bytes with no value (its ucontext's 448, pstate), then reads them: the marks after the call read the
# arguments as the call found them, not x0 the result has replaced. Then mach-arm64-sigmask's steps: exit 0, or the failing step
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
	mov	x22, #2
	mov	x8, #172
	svc	#0
	mov	x1, #10
	mov	x8, #129
	svc	#0
	mov	x22, #3
	adrp	x2, cur
	add	x2, x2, :lo12:cur
	mov	x0, #0
	mov	x1, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	adrp	x10, cur
	add	x10, x10, :lo12:cur
	ldr	x9, [x10]
	cmp	x9, #0x800
	b.ne	fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

handler:
	add x0, x2, #448
	mov x1, #8
	mov x9, x2
	mov x8, #136
	svc #0
	mov x2, x9
	ldr x9, [x2, #448]
	ldr	x9, [x2, #40]
	orr	x9, x9, #0x800
	str	x9, [x2, #40]
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
cur:	.zero	8
