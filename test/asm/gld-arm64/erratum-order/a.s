// In which order do the rooms come in the table of symbols, and by which numbers, when the script turns the sections round?
	.macro	trap	to, reg=x9
	adrp	\reg, \to
	str	x4, [x5, x6]
	ldr	w7, [\reg, #:lo12:\to]
	.endm
	.section .text.early, "ax"
	.balign	4096
	.space	0xff8
	trap	there
	.section .said, ""
	.section .text.late, "ax"
	.balign	4096
	.space	0xff8
	trap	there
	.text
	nop
	.data
there:	.xword	7
