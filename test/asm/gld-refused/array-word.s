# Our own, for gld-check: a list of constructors by a word, not a number.
	.text
	.globl _start
_start:	ret
	.section .init_array.last,"aw",@init_array
	.quad _start
