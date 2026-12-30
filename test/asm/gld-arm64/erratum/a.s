// What stands behind code with the sequence of erratum 843419, in which order, under which names? Two places, one a word later than the other.
	.macro	trap	to, reg=x9
	adrp	\reg, \to
	str	x4, [x5, x6]
	ldr	w7, [\reg, #:lo12:\to]
	.endm
	.text
	.space	0xff8
	trap	there
	ret
	.balign	4096
	.space	0xffc
	adrp	x3, there + 0x3000
	ldrb	w1, [x2], #1
	nop
	str	x3, [x3, #:lo12:there]
	ret
	.data
	.balign	16
there:	.xword	7
