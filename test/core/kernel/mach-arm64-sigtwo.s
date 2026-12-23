# crs23-signals-1223 (doc/core/SPEC.md §44.10), from its reading (S1): SIGUSR1 and SIGUSR2 pending together (both blocked, both sent, then both
# unblocked by one rt_sigprocmask): Linux sets up SIGUSR1's frame, then SIGUSR2's on it, so SIGUSR2's handler runs first ("ba"), with SIGUSR1
# blocked while it runs (the first frame's mask), and SIGUSR1's after; at the end the mask is the program's again, empty. Exit 0, or the step
# exit: 0
	.text
	.globl	_start
_start:	mov	x22, #1
	adrp	x1, act
	add	x1, x1, :lo12:act
	adr	x9, handler
	str	x9, [x1]
	mov	x9, #0x4000000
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
	adrp	x1, act
	add	x1, x1, :lo12:act
	mov	x0, #12
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cbnz	x0, fail
	mov	x22, #2
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x9, #0xa00
	str	x9, [x1]
	mov	x0, #0
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	mov	x8, #172
	svc	#0
	mov	x24, x0
	mov	x1, #10
	mov	x8, #129
	svc	#0
	mov	x0, x24
	mov	x1, #12
	mov	x8, #129
	svc	#0
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x0, #1
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	mov	x22, #3
	adrp	x10, log
	add	x10, x10, :lo12:log
	ldrb	w9, [x10]
	cmp	w9, #12
	b.ne	fail
	mov	x22, #4
	ldrb	w9, [x10, #1]
	cmp	w9, #10
	b.ne	fail
	mov	x22, #5
	ldr	x9, [x10, #8]
	tst	x9, #0x200
	b.eq	fail
	mov	x22, #6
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
	cbnz	x9, fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

handler:
	mov	x20, x0
	adrp	x10, log
	add	x10, x10, :lo12:log
	ldr	x11, [x10, #16]
	strb	w20, [x10, x11]
	add	x11, x11, #1
	str	x11, [x10, #16]
	cmp	x20, #12
	b.ne	1f
	mov	x0, #0
	mov	x1, #0
	add	x2, x10, #8
	mov	x3, #8
	mov	x8, #135
	svc	#0
1:	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
set:	.zero	8
log:	.zero	24
cur:	.zero	8
