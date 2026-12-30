// Which sections take a number before a weak symbol's: those of the output, as they come out, and .text is read only whatever is put into it.
	.section .kept, "aw"
	.balign	8
	.weak	nobody
	.xword	nobody, nobody
	.text
	nop
