# arm64 on the flat dialect (doc/core/SPEC.md §46.9): rt_sigpending writes over bytes that a handler's frame has no value for (the context's pstate, at 448), and they
# are read again: the call's result takes the register of its first argument, the address. The exit status 0, or the number of the failing step
# exit: 0
	.text
	.globl	_start
_start:	mov	x22, #1
	adrp	x1, act
	add	x1, x1, :lo12:act
	adr	x9, handler
	str	x9, [x1]
	mov	x9, #4
	orr	x9, x9, #0x4000000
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
	movz	x19, #0x5a5a
	movk	x19, #0x1234, lsl #48
	mov	x1, #10
	mov	x8, #129
	svc	#0
after:	cbnz	x0, fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

handler:
	add	x10, x2, #448
	mov	x0, x10
	mov	x1, #8
	mov	x8, #136
	svc	#0
	ldr	x9, [x10]
	cbnz	x9, fail
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
seen:	.zero	24
