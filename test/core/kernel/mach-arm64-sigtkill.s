# crs23-clone-1223's merge with crs23-signals-1223 (doc/core/SPEC.md §44.10, item 4): as siglater, both signals sent by tkill to the calling
# thread and their handlers under SA_SIGINFO: SIGUSR1's sa_mask holds SIGUSR2, so SIGUSR2 comes after SIGUSR1's rt_sigreturn, a signal the
# lowering defers and raises again. Its siginfo keeps tkill's si_code, SI_TKILL (-6), as SIGUSR1's: never kill's SI_USER (0). Exit 0, or
# the failing step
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
	adrp	x10, codes
	add	x10, x10, :lo12:codes
	ldrsw	x9, [x10]
	cmn	x9, #6
	b.ne	fail
	mov	x22, #6
	ldrsw	x9, [x10, #4]
	cmn	x9, #6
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
	ldr	w9, [x1, #8]
	adrp	x10, codes
	add	x10, x10, :lo12:codes
	cmp	x20, #10
	b.eq	1f
	str	w9, [x10, #4]
	ret
1:	str	w9, [x10]
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
set:	.zero	8
log:	.zero	24
codes:	.zero	8
