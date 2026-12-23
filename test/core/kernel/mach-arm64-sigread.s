# crs23-signals-1223 (doc/core/SPEC.md §44.10): a handler of SIGUSR1 (SA_SIGINFO, SA_RESTORER) that kill sends the program itself reads one
# register and the pc through its ucontext (musl's mcontext_t: regs at 184, pc at 440): x19 as the program set it, the address after the svc;
# x0, x1 and x2 the signal, its siginfo (si_signo 10) and the ucontext 128 bytes above it. The exit status 0, or the number of the failing step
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
	adrp	x10, seen
	add	x10, x10, :lo12:seen
	mov	x22, #3
	ldr	x9, [x10]
	cmp	x9, x19
	b.ne	fail
	mov	x22, #4
	ldr	x9, [x10, #8]
	adr	x11, after
	cmp	x9, x11
	b.ne	fail
	mov	x22, #5
	ldr	x9, [x10, #16]
	cmp	x9, #1
	b.ne	fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

handler:
	adrp	x10, seen
	add	x10, x10, :lo12:seen
	ldr	x9, [x2, #336]
	str	x9, [x10]
	ldr	x9, [x2, #440]
	str	x9, [x10, #8]
	// the arguments: the signal, si_signo, the ucontext 128 bytes above the siginfo
	mov	x11, #0
	cmp	x0, #10
	b.ne	1f
	ldr	w9, [x1]
	cmp	w9, #10
	b.ne	1f
	add	x9, x1, #128
	cmp	x9, x2
	b.ne	1f
	mov	x11, #1
1:	str	x11, [x10, #16]
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
seen:	.zero	24
