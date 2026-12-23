# crs23-signals-1223 (doc/core/SPEC.md §44.10), from its reading: a handler that adds SIGUSR2 to its ucontext's uc_sigmask (arm64's at 128+40 above the siginfo: the
# ucontext's 40): after rt_sigreturn the program's mask holds SIGUSR2 (bit 11). Exit 0, or the failing step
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
