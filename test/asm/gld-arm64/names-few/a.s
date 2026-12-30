// Has ld's table a third name of its own, behind the files'? 3036 here and the two before them leave a table of 4051 as it is; one more would let it grow.
	.macro	asked
	.weak	unknown\@
	.word	unknown\@
	.endm
	.macro	told
	.globl	known\@
known\@:
	.endm
	.section .unwanted, ""
	.rept	3016
	asked
	.endr
	.text
	.rept	20
	told
	.endr
	nop
