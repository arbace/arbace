# CRS23 row 12 (doc/core/SPEC.md §44.6): code made while the program runs: a ret written into a page, mprotect makes it executable, a call to it; this processor returns and ends with 0
# exit: 0
	.text
	.globl	_start
_start:	mov	x19, #1
	mov	x0, #0
	mov	x1, #0x1000
	mov	x2, #3
	mov	x3, #0x22
	mov	x4, #-1
	mov	x5, #0
	mov	x8, #222
	svc	#0
	mov	x20, x0
	movz	w9, #0x03c0
	movk	w9, #0xd65f, lsl #16	// ret
	str	w9, [x20]
	mov	x0, x20
	mov	x1, #0x1000
	mov	x2, #5
	mov	x8, #226
	svc	#0
	cbnz	x0, fail
	blr	x20
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x19
	mov	x8, #93
	svc	#0
