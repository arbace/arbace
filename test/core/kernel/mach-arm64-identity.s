# arm64 on the flat dialect (doc/core/SPEC.md §44.6, mach-speed-1223): an integer word by a number that changes nothing (a shift by 0, an
# addition, subtraction, or, xor of 0, an and of every bit of its type) is its operand: lsr's shift into the field (shl by 0) and dup of the
# upper lane (shr by 0, and of -1), three words that were 6 lines of the text (794, now at most :lines' 788). 6 or 1, 7; by 2, 3; and 1, 4
# exit: 4
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	mov	x1, #6
	mov	x2, #1
	orr	x3, x1, x2
	lsr	x4, x3, #1
	add	x5, x4, x2
	orr	x5, x5, xzr
	ins	v0.d[1], x5
	dup	d1, v0.d[1]
	fmov	x6, d1
	mov	x0, x6
	mov	x8, #93
	svc	#0
	.size	_start, .-_start
