# the same with an empty string at a place of 8, so that all want one alignment: a string is held by one that has a place for it
	.section .rodata.str, "aMS", @progbits, 1
	.balign	8
	.asciz	"tide"
	.balign	8
	.asciz	"low tide"
	.balign	8
	.asciz	"spring tide of the year"
	.balign	8
	.asciz	"the high tide"
	.balign	8
	.asciz	"neaptide"
	.balign	8
	.asciz	"an old, strong tide"
	.balign	8
	.asciz	"yes, the riptide"
	.balign	8
	.asciz	"12345678tide"
	.balign	8
	.asciz	"a12345678tide"
	.balign	8
	.asciz	"abcdefghijklmnoptide"
	.balign	8
	.asciz	"rip"
	.balign	8
	.asciz	"ode"
	.balign	8
	.asciz	""
	.text
	.globl	_start
_start:	ret
