# a library for the links that end
	.text
	.globl helps
	.type helps, @function
helps:
	ret
	.size helps, .-helps
	.data
	.globl unsized
	.type unsized, @object
unsized: .quad 1
	.section .tdata, "awT", @progbits
	.globl each_helper
	.type each_helper, @object
each_helper: .quad 2
	.size each_helper, 8
