# crs23-fpsr (doc/core/SPEC.md §44.10): FPSR's exceptions in a signal's frame. 0/0 sets IOC (bit 0) before the kill; the handler (SA_SIGINFO)
# finds it in its fpsimd_context (the ucontext's 472), and writes DZC (bit 1) alone there: Linux gives the program that FPSR after rt_sigreturn,
# and so does the flat run, FPSR's bits being cells. Exit 0; 3 when the handler found IOC clear, 4 when the context's FPSR was not read back.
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
	msr	fpsr, xzr
	movi	v1.2s, #0
	fdiv	s0, s1, s1
	mov	x22, #2
	mov	x8, #172
	svc	#0
	mov	x1, #10
	mov	x8, #129
	svc	#0
	adrp	x1, seen
	ldr	x22, [x1, :lo12:seen]
	cbnz	x22, fail
	mov	x22, #4
	mrs	x9, fpsr
	cmp	x9, #2
	b.ne	fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

handler:
	ldr	w9, [x2, #472]
	and	w9, w9, #1
	eor	w9, w9, #1
	mov	w10, #3
	mul	w9, w9, w10
	adrp	x10, seen
	str	x9, [x10, :lo12:seen]
	mov	w9, #2
	str	w9, [x2, #472]
	ret

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
seen:	.zero	8
