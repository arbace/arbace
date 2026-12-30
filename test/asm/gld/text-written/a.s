# .text with what is to be written in it, and a section of another name with the same
	.section .kept, "aw"
	.long	1
	.section .other, "aw"
	.long	2
	.text
	.globl	_start
_start:	nop
	.section .more, "ax"
	nop
