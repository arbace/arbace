	.macro	trap	to, reg=x9
	adrp	\reg, \to
	str	x4, [x5, x6]
	ldr	w7, [\reg, #:lo12:\to]
	.endm
	.section .text.late, "ax"
	.balign	4096
	.space	0xffc
	trap	here
	.data
here:	.xword	8
