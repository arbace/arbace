	.macro	trap	to, reg=x9
	adrp	\reg, \to
	str	x4, [x5, x6]
	ldr	w7, [\reg, #:lo12:\to]
	.endm
	.text
	.space	0xfe0
	trap	there_too
	.space	0xffc
	trap	there_too, x11
	.data
there_too: .xword	8
