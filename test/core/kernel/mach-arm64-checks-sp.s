# arm64 on the flat dialect (doc/core/SPEC.md §44.6, mach-speed-1223): a check passed is forgotten where a cell it reads is written. SP is
# aligned at the first store and moved by 8 before the second, which must trap (this processor: SIGBUS, 135); known passed, the second
# store would go on and the program end with 0 (the control :checks-forever)
# exit: 135
	.text
	.globl	_start
	.type	_start,@function
_start:	sub	sp, sp, #16
	str	xzr, [sp]
	add	x9, sp, #8
	mov	sp, x9
	str	xzr, [sp]
	mov	x0, #0
	mov	x8, #93
	svc	#0
	.size	_start, .-_start
