# crs23-signals-1223 (doc/core/SPEC.md §44.10), from the reading of S1's cure (q-limread): as sigheld, but SIGUSR1's handler reads its
# uc_sigmask (Linux: the mask before, 0) and changes nothing; SIGUSR2's handler runs after its rt_sigreturn. Exit 0, or the failing step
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
	adrp	x1, act
	add	x1, x1, :lo12:act
	mov	x9, #0x800
	str	x9, [x1, #24]
	mov	x0, #10
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cbnz	x0, fail
	adrp	x1, act
	add	x1, x1, :lo12:act
	mov	x9, #0
	str	x9, [x1, #24]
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
	cmp	w9, #10
	b.ne	fail
	mov	x22, #4
	ldrb	w9, [x10, #1]
	cmp	w9, #12
	b.ne	fail
	mov	x22, #5
	adrp	x10, seen
	add	x10, x10, :lo12:seen
	ldr	x9, [x10]
	cbnz	x9, fail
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
	cmp	x20, #10
	b.ne	1f
	ldr	x9, [x2, #40]
	adrp	x10, seen
	add	x10, x10, :lo12:seen
	str	x9, [x10]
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
seen:	.zero	8
flag:	.zero	8
