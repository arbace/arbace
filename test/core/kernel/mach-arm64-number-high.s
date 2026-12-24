# mach-silent-1224 (doc/core/SPEC.md §47.5): mach-amd64-number-high's twin: Linux takes a system call's number from W8 (do_el0_svc's
# `regs->regs[8]` handed on as an int) and a signal's from W0. Exit 0, or the failing step: 1 getpid by 0x1000000ac gives another answer, 2
# rt_sigaction of 0x10000000a is refused, 3 the action it set is not SIGUSR1's
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	sub	sp, sp, #64
	mov	x8, #172
	svc	#0
	mov	x19, x0
	mov	x8, #172
	movk	x8, #1, lsl #32
	svc	#0
	cmp	x0, x19
	mov	x0, #1
	b.ne	out
	mov	x1, #1
	stp	x1, xzr, [sp]
	stp	xzr, xzr, [sp, #16]
	mov	x0, #10
	movk	x0, #1, lsl #32
	mov	x1, sp
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cmp	x0, #0
	mov	x0, #2
	b.ne	out
	mov	x0, #10
	mov	x1, #0
	add	x2, sp, #32
	mov	x3, #8
	mov	x8, #134
	svc	#0
	ldr	x1, [sp, #32]
	cmp	x1, #1
	mov	x0, #3
	b.ne	out
	mov	x0, #0
out:	mov	x8, #93
	svc	#0
	brk	#1
	.size	_start, .-_start
