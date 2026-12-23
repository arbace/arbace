# crs23-signals-1223 (doc/core/SPEC.md §44.10): a handler of SIGUSR1 that kill sends the program itself changes two registers in its ucontext
# (musl's mcontext_t: regs at 184), x0, the result of kill, to 77 and x20 to 99; rt_sigreturn, by the restorer, gives the program both. x21, which
# the handler changes itself and not in the context, is the program's again. The exit status 0, or the number of the failing step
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
	mov	x20, #5
	mov	x21, #6
	mov	x1, #10
	mov	x8, #129
	svc	#0
	cmp	x0, #77
	b.ne	fail
	mov	x22, #3
	cmp	x20, #99
	b.ne	fail
	mov	x22, #4
	cmp	x21, #6
	b.ne	fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

handler:
	mov	x9, #77
	str	x9, [x2, #184]
	mov	x9, #99
	str	x9, [x2, #344]
	mov	x21, #55
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
