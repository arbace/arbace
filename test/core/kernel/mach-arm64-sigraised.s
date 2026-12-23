# crs23-fpsr (doc/core/SPEC.md §44.10; amd64's mach-amd64-sigraised, crs23-mxcsr's): 1/0 raises DZC (bit 1) and the program never reads
# FPSR itself; its handler (SA_SIGINFO) exits with the FPSR of its fpsimd_context (the ucontext's 472). The frame's read is a read: the
# exceptions are kept for it (the control :signal-floats-unseen).
# exit: 2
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
	fmov	s1, #1.0
	movi	v2.2s, #0
	fdiv	s0, s1, s2
	mov	x22, #3
	mov	x8, #172
	svc	#0
	mov	x1, #10
	mov	x8, #129
	svc	#0
fail:	mov	x0, x22
	mov	x8, #93
	svc	#0

handler:
	ldr	w0, [x2, #472]
	mov	x8, #93
	svc	#0

restorer:
	mov	x8, #139
	svc	#0

	.data
	.p2align 3
act:	.zero	32
