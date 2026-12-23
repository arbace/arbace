# crs23-fpsr's second cut (doc/core/SPEC.md §47.12): f reads FPSR into x0 and returns it; g calls f and returns x0 as it came; _start reads it.
# The read is used two returns up: followed through g to its caller, the exceptions are kept (0/0 sets IOC, bit 0). The control
# :returns-unfollowed, a value at a return taken for unused, refuses _start's read of x0.
# exit: 1
	.text
	.globl	_start
_start:	bl	g
	and	x0, x0, #1
	mov	x8, #93
	svc	#0
	brk	#0
g:	stp	x29, x30, [sp, #-16]!
	bl	f
	ldp	x29, x30, [sp], #16
	ret
f:	movi	v1.2s, #0
	fdiv	s0, s1, s1
	mrs	x0, fpsr
	ret
