# the alignment written for a section that stands where its script puts it, at an address without the alignment its input asks for
	.text
	.globl _start
_start:	nop
	.irp	n, half, quarter, none, whole
	.section .\n, "aw"
	.balign	16
	.long	1
	.endr
