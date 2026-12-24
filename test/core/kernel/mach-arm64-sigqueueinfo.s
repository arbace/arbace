# crs23-clone-1223's merge with crs23-signals-1223 (doc/core/SPEC.md §44.11, item 3's call): rt_tgsigqueueinfo's errors in Linux's order
# (do_rt_tgsigqueueinfo): a tid of 0 is EINVAL (2); SI_USER's si_code sent to another thread is EPERM before the thread is looked for, so a
# pid and a tid that name nothing give EPERM (3); SI_QUEUE's (-1) to a tid that names nothing, ESRCH (4); to the calling thread itself, the
# signal with its si_code, which the handler reads under SA_SIGINFO (5, 6). Exit 0, or the failing step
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
	mov	x0, #10
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	cbnz	x0, fail
	mov	x8, #172
	svc	#0
	mov	x24, x0
	mov	x8, #178
	svc	#0
	mov	x25, x0
	adrp	x3, info
	add	x3, x3, :lo12:info
	mov	w9, #10
	str	w9, [x3]
	str	wzr, [x3, #8]
	mov	x22, #2
	mov	x0, x24
	mov	x1, #0
	mov	x2, #10
	mov	x8, #240
	svc	#0
	cmn	x0, #22
	b.ne	fail
	mov	x22, #3
	movz	x0, #0x7ff0, lsl #16
	movz	x1, #0x7ff0, lsl #16
	mov	x2, #10
	mov	x8, #240
	svc	#0
	cmn	x0, #1
	b.ne	fail
	mov	x22, #4
	mov	w9, #-1
	str	w9, [x3, #8]
	mov	x0, x24
	movz	x1, #0x7ff0, lsl #16
	mov	x2, #10
	mov	x8, #240
	svc	#0
	cmn	x0, #3
	b.ne	fail
	mov	x22, #5
	mov	x0, x24
	mov	x1, x25
	mov	x2, #10
	mov	x8, #240
	svc	#0
	cbnz	x0, fail
	adrp	x10, seen
	add	x10, x10, :lo12:seen
	ldr	x9, [x10]
	cmp	x9, #1
	b.ne	fail
	mov	x22, #6
	ldrsw	x9, [x10, #8]
	cmn	x9, #1
	b.ne	fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

handler:
	ldr	w9, [x1, #8]
	adrp	x10, seen
	add	x10, x10, :lo12:seen
	mov	x11, #1
	str	x11, [x10]
	str	w9, [x10, #8]
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
info:	.zero	128
seen:	.zero	16
