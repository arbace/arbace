# crs23-fpsr's second cut (doc/core/SPEC.md §47.12): h, called through a register loaded from memory, hands back what f read of FPSR. Its
# callers are not all known (its address is taken), so the read is used and the exceptions are kept (0/0 sets IOC, bit 0). The control
# :candidates-known, h's callers taken for known, refuses _start's read of x0.
# exit: 1
	.text
	.globl	_start
_start:	adrp	x9, hp
	ldr	x9, [x9, :lo12:hp]
	blr	x9
	and	x0, x0, #1
	mov	x8, #93
	svc	#0
	brk	#0
h:	stp	x29, x30, [sp, #-16]!
	bl	f
	ldp	x29, x30, [sp], #16
	ret
f:	movi	v1.2s, #0
	fdiv	s0, s1, s1
	mrs	x0, fpsr
	ret
	.data
	.p2align	3
hp:	.quad	h
