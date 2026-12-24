# c-silent-2-1223 (doc/core/SPEC.md §44.10): mach-amd64-sigsetup's twin, arm64's struct. SIGUSR1 (SA_RESETHAND) and SIGUSR2
# pending together: Linux sets up both frames before a handler runs, so in SIGUSR2's, which runs first, SIGUSR1's action is SIG_DFL already, and
# the other handler it gives SIGUSR1 there is not the one that runs: the frame set up has the first. Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:	mov	x22, #1
	adrp	x10, act
	add	x10, x10, :lo12:act
	adr	x9, handler
	str	x9, [x10]
	mov	x9, #0x84000000
	str	x9, [x10, #8]
	adr	x9, restorer
	str	x9, [x10, #16]
	str	xzr, [x10, #24]
	adrp	x1, act
	add	x1, x1, :lo12:act
	mov	x0, #10
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cbnz	x0, fail
	adrp	x10, act
	add	x10, x10, :lo12:act
	mov	x9, #0x4000000
	str	x9, [x10, #8]
	adrp	x1, act
	add	x1, x1, :lo12:act
	mov	x0, #12
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cbnz	x0, fail
	mov	x22, #2
	adrp	x10, set
	add	x10, x10, :lo12:set
	mov	x9, #0xa00
	str	x9, [x10]
	adrp	x1, set
	add	x1, x1, :lo12:set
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
	adrp	x19, log
	add	x19, x19, :lo12:log
	ldrb	w9, [x19]
	cmp	w9, #12
	b.ne	fail
	mov	x22, #4
	ldrb	w9, [x19, #1]
	cmp	w9, #10
	b.ne	fail
	mov	x22, #5
	ldrb	w9, [x19, #24]
	cbnz	w9, fail
	mov	x22, #6
	adrp	x20, old
	add	x20, x20, :lo12:old
	ldr	x9, [x20]
	cbnz	x9, fail
	mov	x22, #7
	mov	x1, #0
	mov	x0, #10
	adrp	x2, old
	add	x2, x2, :lo12:old
	mov	x3, #8
	mov	x8, #134
	svc	#0
	ldr	x9, [x20]
	adr	x11, other
	cmp	x9, x11
	b.ne	fail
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
	adrp	x10, act
	add	x10, x10, :lo12:act
	adr	x9, other
	str	x9, [x10]
	adrp	x1, act
	add	x1, x1, :lo12:act
	mov	x0, #10
	adrp	x2, old
	add	x2, x2, :lo12:old
	mov	x3, #8
	mov	x8, #134
	svc	#0
1:	ret

other:
	adrp	x10, log
	add	x10, x10, :lo12:log
	mov	w9, #1
	strb	w9, [x10, #24]
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
set:	.zero	8
log:	.zero	32
old:	.zero	32
