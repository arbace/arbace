# Our own, for gld-check: lists of constructors, whose numbers are no order of their names.
	.text
	.globl _start
_start:	movq begin, %rax
	ret
one:	ret
two:	ret
	.section .init_array,"aw",@init_array
	.quad one
	.section .init_array.1000,"aw",@init_array
	.quad two
	.section .init_array.00200,"aw",@init_array
	.quad one
	.section .fini_array.65000,"aw",@fini_array
	.quad one
