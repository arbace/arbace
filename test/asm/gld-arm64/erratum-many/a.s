// And of many places in one section?
	.macro	trap	to, reg=x9
	adrp	\reg, \to
	str	x4, [x5, x6]
	ldr	w7, [\reg, #:lo12:\to]
	.endm
	.text
	.space	0xff8
	.rept	8
	trap	there, x17
	.space	0xff4
	.endr
	ret
	.data
there:	.xword	7
