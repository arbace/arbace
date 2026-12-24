# crs23-signals-1223 (doc/core/SPEC.md §44.10), from its reading: a handler (SA_SIGINFO) that sets FPCR's RMode to toward zero (bits 22-23) in its fpsimd_context (the
# ucontext's 476): Linux gives the program that FPCR after rt_sigreturn. Since crs23-fpcr-1223 FPCR's mode is a cell, read back from the frame (until then a trap by name).
# On this processor: exit 0, or the step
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
	mrs	x9, fpcr
	lsr	x9, x9, #22
	and	x9, x9, #3
	cmp	x9, #3
	b.ne	fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

handler:
	ldr	w9, [x2, #476]
	orr	w9, w9, #0xc00000
	str	w9, [x2, #476]
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
