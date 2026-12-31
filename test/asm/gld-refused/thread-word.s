# Our own, for gld-check: the distance of a thread-local in an instruction that can't take it as a number.
	.text
	.globl more
more:	cmpq x@gottpoff(%rip), %rcx
