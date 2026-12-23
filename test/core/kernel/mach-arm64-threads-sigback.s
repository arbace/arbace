# crs23-clone-1223's merge with crs23-signals-1223 (doc/core/SPEC.md §44.10 and §44.11, item 3): two threads. The main thread blocks SIGUSR1 and
# SIGUSR2 and makes a thread, which unblocks every signal and waits by futex; the main thread sends both by tkill to itself and unblocks them.
# SIGUSR1's sa_mask holds SIGUSR2, which comes after SIGUSR1's rt_sigreturn, a signal the lowering defers and raises again: it comes back to
# the main thread, to which tkill sent it (gettid in the handler), with tkill's si_code, never to the process, where the other thread, which
# blocks nothing, would take it. Exit 0, or the failing step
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
	mov	x0, #0x0f00
	movk	x0, #0x3d, lsl #16
	adrp	x1, stktop
	add	x1, x1, :lo12:stktop
	adrp	x2, ptid
	add	x2, x2, :lo12:ptid
	adrp	x3, tlsblk
	add	x3, x3, :lo12:tlsblk
	adrp	x4, ctid
	add	x4, x4, :lo12:ctid
	mov	w9, #1
	str	w9, [x4]
	mov	x8, #220
	svc	#0
	cbz	x0, child
	tbnz	x0, #63, fail
	mov	x19, #3
1:	mov	x8, #124
	svc	#0
	subs	x19, x19, #1
	b.ne	1b
	mov	x22, #3
	mov	x8, #178
	svc	#0
	mov	x24, x0
	mov	x1, #10
	mov	x8, #130
	svc	#0
	cbnz	x0, fail
	mov	x0, x24
	mov	x1, #12
	mov	x8, #130
	svc	#0
	cbnz	x0, fail
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x0, #1
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	mov	x22, #4
	adrp	x10, log
	add	x10, x10, :lo12:log
	ldrb	w9, [x10]
	cmp	w9, #10
	b.ne	fail
	mov	x22, #5
	ldrb	w9, [x10, #1]
	cmp	w9, #12
	b.ne	fail
	mov	x22, #6
	adrp	x10, codes
	add	x10, x10, :lo12:codes
	ldrsw	x9, [x10, #4]
	cmn	x9, #6
	b.ne	fail
	mov	x22, #7
	adrp	x10, tids
	add	x10, x10, :lo12:tids
	ldr	x9, [x10, #8]
	cmp	x9, x24
	b.ne	fail
	mov	x22, #8
	ldr	x9, [x10]
	cmp	x9, x24
	b.ne	fail
	mov	x0, #0
	mov	x8, #94
	svc	#0
fail:	mov	x0, x22
	mov	x8, #94
	svc	#0

child:	mov	x0, #2
	adrp	x1, none
	add	x1, x1, :lo12:none
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
2:	adrp	x0, gate
	add	x0, x0, :lo12:gate
	ldr	w2, [x0]
	cbnz	w2, 3f
	mov	x1, #0
	mov	x3, #0
	mov	x8, #98
	svc	#0
	b	2b
3:	mov	x0, #0
	mov	x8, #93
	svc	#0

handler:
	mov	x20, x0
	ldr	w21, [x1, #8]
	mov	x8, #178
	svc	#0
	mov	x23, x0
	adrp	x10, log
	add	x10, x10, :lo12:log
	ldr	x11, [x10, #16]
	strb	w20, [x10, x11]
	add	x11, x11, #1
	str	x11, [x10, #16]
	adrp	x10, codes
	add	x10, x10, :lo12:codes
	adrp	x12, tids
	add	x12, x12, :lo12:tids
	cmp	x20, #10
	b.eq	4f
	str	w21, [x10, #4]
	str	x23, [x12, #8]
	ret
4:	str	w21, [x10]
	str	x23, [x12]
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
set:	.zero	8
none:	.zero	8
log:	.zero	24
codes:	.zero	8
tids:	.zero	16
gate:	.dword	0
ptid:	.dword	0
ctid:	.dword	0
tlsblk:	.dword	0, 0
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
