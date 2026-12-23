# crs23-fpsr's second cut (doc/core/SPEC.md §47.12): f reads FPSR into x0 and returns it, as libgcc's __sfp_handle_exceptions does, and its one
# caller sets x0 before any use: no instruction uses what it read, so the read leaves x0 without a value and FPSR's exceptions are kept nowhere
# (the fdiv accrues nothing). Its text's lines are held (:lines; the control :reads-all-used, every read used, is longer).
# exit: 5
	.text
	.globl	_start
_start:	bl	f
	mov	x0, #5
	mov	x8, #93
	svc	#0
	brk	#0
f:	movi	v1.2s, #0
	fdiv	s0, s1, s1
	mrs	x0, fpsr
	ret
