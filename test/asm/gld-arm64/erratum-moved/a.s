// Which places are mended when the rooms before them move them: one that comes only then, one that goes?
	.macro	trap	to, reg=x9
	adrp	\reg, \to
	str	x4, [x5, x6]
	ldr	w7, [\reg, #:lo12:\to]
	.endm
	.text
	.space	0xff8
	trap	there
	.space	0x10
	.data
there:	.xword	7
