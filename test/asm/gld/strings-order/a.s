# merged strings at places of 8, the zeros between them at any: a string is held by the next in the order of their ends, or by none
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
	.balign	4
	.asciz	"rip"
	.balign	8
	.asciz	"ode"
	.text
	.globl	_start
_start:	ret
