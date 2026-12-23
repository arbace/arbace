# mach-signals-1223 (doc/core/SPEC.md §44.10): a real-time signal is queued each time it is sent, with its siginfo, a standard one once; Linux takes
# the thread's own first (tkill's 12), then the process's, the lowest number first, each number in its order. Then three of one number under
# SA_NODEFER: three frames, the last set up runs first. Then rt_sigtimedwait takes them. 64 is the last there is. A size that is not 8 is refused. Exit 0, or the failing step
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
	mov	x0, #64
	adrp	x1, one
	add	x1, x1, :lo12:one
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #3
	mov	x0, #10
	adrp	x1, one
	add	x1, x1, :lo12:one
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #4
	mov	x0, #12
	adrp	x1, one
	add	x1, x1, :lo12:one
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #5
	mov	x0, #34
	adrp	x1, one
	add	x1, x1, :lo12:one
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #6
	mov	x0, #0
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #7
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #64
	adrp	x2, i1
	add	x2, x2, :lo12:i1
	mov	x8, #138
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #8
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #34
	adrp	x2, i2
	add	x2, x2, :lo12:i2
	mov	x8, #138
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #9
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #34
	adrp	x2, i3
	add	x2, x2, :lo12:i3
	mov	x8, #138
	svc	#0
	cmp	x0, #0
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
	mov	x1, #10
	mov	x8, #129
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #12
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #10
	mov	x8, #129
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #13
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #12
	mov	x8, #130
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #14
	adrp	x0, got
	add	x0, x0, :lo12:got
	mov	x1, #8
	mov	x8, #136
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #15
	adrp	x9, got
	ldr	x9, [x9, :lo12:got]
	adrp	x10, set
	ldr	x10, [x10, :lo12:set]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #16
	mov	x0, #1
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #17
	adrp	x0, got
	add	x0, x0, :lo12:got
	mov	x1, #8
	mov	x8, #136
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #18
	adrp	x9, got
	ldr	x9, [x9, :lo12:got]
	adrp	x10, zero
	ldr	x10, [x10, :lo12:zero]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #19
	mov	x0, #34
	adrp	x1, nodefer
	add	x1, x1, :lo12:nodefer
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #20
	mov	x0, #0
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #21
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #34
	adrp	x2, i1
	add	x2, x2, :lo12:i1
	mov	x8, #138
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #22
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #34
	adrp	x2, i2
	add	x2, x2, :lo12:i2
	mov	x8, #138
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #23
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #34
	adrp	x2, i3
	add	x2, x2, :lo12:i3
	mov	x8, #138
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #24
	mov	x0, #1
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #25
	adrp	x9, log+0
	ldr	x9, [x9, :lo12:log+0]
	adrp	x10, want+0
	ldr	x10, [x10, :lo12:want+0]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #26
	adrp	x9, log+8
	ldr	x9, [x9, :lo12:log+8]
	adrp	x10, want+8
	ldr	x10, [x10, :lo12:want+8]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #27
	adrp	x9, log+16
	ldr	x9, [x9, :lo12:log+16]
	adrp	x10, want+16
	ldr	x10, [x10, :lo12:want+16]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #28
	adrp	x9, log+24
	ldr	x9, [x9, :lo12:log+24]
	adrp	x10, want+24
	ldr	x10, [x10, :lo12:want+24]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #29
	adrp	x9, log+32
	ldr	x9, [x9, :lo12:log+32]
	adrp	x10, want+32
	ldr	x10, [x10, :lo12:want+32]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #30
	adrp	x9, log+40
	ldr	x9, [x9, :lo12:log+40]
	adrp	x10, want+40
	ldr	x10, [x10, :lo12:want+40]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #31
	adrp	x9, log+48
	ldr	x9, [x9, :lo12:log+48]
	adrp	x10, want+48
	ldr	x10, [x10, :lo12:want+48]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #32
	adrp	x9, log+56
	ldr	x9, [x9, :lo12:log+56]
	adrp	x10, want+56
	ldr	x10, [x10, :lo12:want+56]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #33
	adrp	x9, log+64
	ldr	x9, [x9, :lo12:log+64]
	adrp	x10, want+64
	ldr	x10, [x10, :lo12:want+64]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #34
	adrp	x9, count
	ldr	x9, [x9, :lo12:count]
	adrp	x10, wantn
	ldr	x10, [x10, :lo12:wantn]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #35
	mov	x0, #0
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #36
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #64
	adrp	x2, i1
	add	x2, x2, :lo12:i1
	mov	x8, #138
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #37
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #34
	adrp	x2, i2
	add	x2, x2, :lo12:i2
	mov	x8, #138
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #38
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #34
	adrp	x2, i3
	add	x2, x2, :lo12:i3
	mov	x8, #138
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #39
	adrp	x0, set
	add	x0, x0, :lo12:set
	adrp	x1, out
	add	x1, x1, :lo12:out
	adrp	x2, zero
	add	x2, x2, :lo12:zero
	mov	x3, #8
	mov	x8, #137
	svc	#0
	cmp	x0, #34
	b.ne	fail
	mov	x22, #40
	adrp	x9, out+24
	ldr	x9, [x9, :lo12:out+24]
	adrp	x10, i2+24
	ldr	x10, [x10, :lo12:i2+24]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #41
	adrp	x9, out+16
	ldr	x9, [x9, :lo12:out+16]
	adrp	x10, i2+16
	ldr	x10, [x10, :lo12:i2+16]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #42
	adrp	x0, set
	add	x0, x0, :lo12:set
	mov	x1, #0
	adrp	x2, zero
	add	x2, x2, :lo12:zero
	mov	x3, #8
	mov	x8, #137
	svc	#0
	cmp	x0, #34
	b.ne	fail
	mov	x22, #43
	adrp	x0, set
	add	x0, x0, :lo12:set
	adrp	x1, out
	add	x1, x1, :lo12:out
	mov	x2, #0
	mov	x3, #8
	mov	x8, #137
	svc	#0
	cmp	x0, #64
	b.ne	fail
	mov	x22, #44
	adrp	x9, out+24
	ldr	x9, [x9, :lo12:out+24]
	adrp	x10, i1+24
	ldr	x10, [x10, :lo12:i1+24]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #45
	adrp	x0, set
	add	x0, x0, :lo12:set
	adrp	x1, out
	add	x1, x1, :lo12:out
	adrp	x2, zero
	add	x2, x2, :lo12:zero
	mov	x3, #8
	mov	x8, #137
	svc	#0
	cmn	x0, #11
	b.ne	fail
	mov	x22, #46
	mov	x0, #10
	adrp	x1, one
	add	x1, x1, :lo12:one
	mov	x2, #0
	mov	x3, #4
	mov	x8, #134
	svc	#0
	cmn	x0, #22
	b.ne	fail
	mov	x22, #47
	mov	x0, #0
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x2, #0
	mov	x3, #4
	mov	x8, #135
	svc	#0
	cmn	x0, #22
	b.ne	fail
	mov	x22, #48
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
nodefer:	.quad	handler, 0x40000004, 0, 0
i1:	.long	0, 0, -1, 0, 77, 0, 1, 0
	.zero	96
i2:	.long	0, 0, -1, 0, 77, 0, 2, 0
	.zero	96
i3:	.long	0, 0, -1, 0, 77, 0, 3, 0
	.zero	96
got:	.quad	0
out:	.zero	128
set:	.quad	0x8000000200000a00
zero:	.quad	0, 0
mypid:	.quad	0
want:
	.quad	0x1000000fa0c
	.quad	0x1000000000a
	.quad	0x2ff22
	.quad	0x3ff22
	.quad	0x10000000022
	.quad	0x1ff40
	.quad	0x3ff22
	.quad	0x2ff22
	.quad	0x1ff22
wantn:	.quad	9
count:	.quad	0
log:	.zero	136
