# mach-signals-1223 (doc/core/SPEC.md §44.10): SIGUSR2, whose action has SA_RESETHAND, is blocked by SIGUSR1's sa_mask, both pending and unblocked
# together. Linux takes the action when it sets the frame up, once SIGUSR1's handler has returned: both handlers run, and SIGUSR2's action is
# SIG_DFL after, its flags kept. Exit 0, or the failing step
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
	adrp	x1, first
	add	x1, x1, :lo12:first
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #3
	mov	x0, #12
	adrp	x1, reset
	add	x1, x1, :lo12:reset
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #4
	mov	x0, #0
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #5
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #10
	mov	x8, #129
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #6
	adrp	x0, mypid
	ldr	x0, [x0, :lo12:mypid]
	mov	x1, #12
	mov	x8, #129
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #7
	mov	x0, #1
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #8
	adrp	x9, log+0
	ldr	x9, [x9, :lo12:log+0]
	adrp	x10, want+0
	ldr	x10, [x10, :lo12:want+0]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #9
	adrp	x9, log+8
	ldr	x9, [x9, :lo12:log+8]
	adrp	x10, want+8
	ldr	x10, [x10, :lo12:want+8]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #10
	adrp	x9, count
	ldr	x9, [x9, :lo12:count]
	adrp	x10, wantn
	ldr	x10, [x10, :lo12:wantn]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #11
	mov	x0, #12
	mov	x1, #0
	adrp	x2, old
	add	x2, x2, :lo12:old
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x22, #12
	adrp	x9, old
	ldr	x9, [x9, :lo12:old]
	adrp	x10, zero
	ldr	x10, [x10, :lo12:zero]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #13
	adrp	x9, old+8
	ldr	x9, [x9, :lo12:old+8]
	adrp	x10, reset+8
	ldr	x10, [x10, :lo12:reset+8]
	cmp	x9, x10
	b.ne	fail
	mov	x22, #14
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
first:	.quad	handler, 0x4, 0, 0x800
reset:	.quad	handler, 0x80000004, 0, 0
old:	.zero	32
set:	.quad	0xa00
zero:	.quad	0
mypid:	.quad	0
want:
	.quad	0x1000000000a
	.quad	0x1000000000c
wantn:	.quad	2
count:	.quad	0
log:	.zero	80
