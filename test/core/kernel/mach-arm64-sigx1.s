# crs23-signals-1223 (doc/core/SPEC.md §44.10), from its reading: a handler without SA_SIGINFO on arm64: Linux sets only x0 (arch/arm64/kernel/signal.c sets x1 and x2
# under SA_SIGINFO alone), so x1 is the interrupted program's, kill's second argument (10). The handler keeps x1 in memory. Exit 0, or the step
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
	mov	x22, #2
	mov	x8, #172
	svc	#0
	mov	x1, #10
	mov	x8, #129
	svc	#0
	adrp	x10, got
	add	x10, x10, :lo12:got
	ldr	x9, [x10]
	cmp	x9, #10
	b.ne	fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

handler:
	adrp	x10, got
	add	x10, x10, :lo12:got
	str	x1, [x10]
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
got:	.zero	8
