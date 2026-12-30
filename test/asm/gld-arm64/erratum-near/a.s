// When does ADR take the place of ADRP, and what stands behind the code then? Of each reach the last page and the one beyond it.
	.macro	trap	to, reg=x9
	adrp	\reg, \to
	str	x4, [x5, x6]
	ldr	w7, [\reg, #:lo12:\to]
	.endm
	.text
	.space	0xff8
	trap	last
	.space	0xff4
	trap	beyond
	.space	0xff4
	trap	near
	ret
near:	.word	3
	.data
	.space	0
last = . - 0x2000
beyond = .
	.xword	7
