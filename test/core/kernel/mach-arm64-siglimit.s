# mach-signals-1223 (doc/core/SPEC.md §44.10): RLIMIT_SIGPENDING at 0. A real-time signal with a siginfo is refused (EAGAIN: rt_sigqueueinfo, tkill);
# kill's arrives, once however often, without its siginfo; a standard one by tkill arrives without it, by kill with it (__send_signal_locked).
# Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:
	mov	x22, #1
	mov	x8, #172
	svc	#0
	adrp	x9, mypid
	str	x0, [x9, :lo12:mypid]
	mov	x22, #2
	mov	x0, #10
	adrp	x1, one
	add	x1, x1, :lo12:one
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #3
	mov	x0, #12
	adrp	x1, one
	add	x1, x1, :lo12:one
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #4
	mov	x0, #34
	adrp	x1, one
	add	x1, x1, :lo12:one
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #5
	mov	x0, #0
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #6
	mov	x0, #0
	mov	x1, #11
	mov	x2, #0
	adrp	x3, lim
	add	x3, x3, :lo12:lim
	mov	x8, #261
	svc	#0
	cmp	x0, #0
	b.ne	fail
	adrp	x9, zero
	ldr	x9, [x9, :lo12:zero]
	adrp	x10, lim
	str	x9, [x10, :lo12:lim]
	mov	x22, #7
	mov	x0, #0
	mov	x1, #11
	adrp	x2, lim
	add	x2, x2, :lo12:lim
	mov	x3, #0
	mov	x8, #261
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #8
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #34
	adrp	x2, i1
	add	x2, x2, :lo12:i1
	mov	x8, #138
	svc	#0
	cmn	x0, #11
	b.ne	fail
	mov	x22, #9
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #34
	mov	x8, #130
	svc	#0
	cmn	x0, #11
	b.ne	fail
	mov	x22, #10
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #34
	mov	x8, #129
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #11
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #34
	mov	x8, #129
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #12
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #12
	mov	x8, #130
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #13
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #10
	mov	x8, #129
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #14
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #10
	adrp	x2, i1
	add	x2, x2, :lo12:i1
	mov	x8, #138
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #15
	mov	x0, #1
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #16
	adrp	x9, log+0
	ldr	x9, [x9, :lo12:log+0]
	adrp	x10, want+0
	ldr	x10, [x10, :lo12:want+0]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #17
	adrp	x9, log+8
	ldr	x9, [x9, :lo12:log+8]
	adrp	x10, want+8
	ldr	x10, [x10, :lo12:want+8]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #18
	adrp	x9, log+16
	ldr	x9, [x9, :lo12:log+16]
	adrp	x10, want+16
	ldr	x10, [x10, :lo12:want+16]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #19
	adrp	x9, count
	ldr	x9, [x9, :lo12:count]
	adrp	x10, wantn
	ldr	x10, [x10, :lo12:wantn]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #20
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

handler:
	ldr	w9, [x1]
	ldrb	w10, [x1, #8]
	orr	x9, x9, x10, lsl #8
	ldrsw	x10, [x1, #8]
	tbz	x10, #63, 1f
	ldr	w10, [x1, #24]
	orr	x9, x9, x10, lsl #16
1:	ldr	w10, [x1, #16]
	adrp	x11, mypid
	ldr	x11, [x11, :lo12:mypid]
	cmp	x10, x11
	b.ne	2f
	mov	x10, #1
	orr	x9, x9, x10, lsl #40
2:	adrp	x12, count
	ldr	x10, [x12, :lo12:count]
	adrp	x11, log
	add	x11, x11, :lo12:log
	str	x9, [x11, x10, lsl #3]
	add	x10, x10, #1
	str	x10, [x12, :lo12:count]
	ret

	.data
	.p2align 3
one:	.quad	handler, 0x4, 0, -1
i1:	.long	0, 0, -1, 0, 77, 0, 1, 0
	.zero	96
lim:	.zero	16
set:	.quad	0x8000000200000a00
zero:	.quad	0
mypid:	.quad	0
want:
	.quad	0xc
	.quad	0x1000000000a
	.quad	0x22
wantn:	.quad	3
count:	.quad	0
log:	.zero	88
