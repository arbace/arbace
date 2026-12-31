# Our own, for gld-check: other contents in a list of constructors.
	.text
	.globl _start
_start:	ret
	.section .init_array.5,"aw",@init_array
	.quad _start
	.data
	.quad 5
