// When does ld's table of names grow, which gives those written their order? 3037 names here and two of ld's own: a table of 4051 grows past 3038.
	.macro	asked
	.weak	unknown\@
	.word	unknown\@
	.endm
	.macro	told
	.globl	known\@
known\@:
	.endm
	.section .unwanted, ""
	.rept	3017
	asked
	.endr
	.text
	.rept	20
	told
	.endr
	nop
