# What ld's own empty sections leave of an output section in a shared object of i386, and program headers with nothing in them. Our own, for gld-check (EPL-1.0).
	.globl one, two
	.text
one:	nop
two:	ret
	.data
	.byte 1
	.bss
	.skip 6
