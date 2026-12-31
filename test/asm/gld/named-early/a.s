# a section that ADDR or LOADADDR names before its own statement has its header there, SIZEOF and ALIGNOF move none
	.globl _start
	.text
_start:	ret
	.data
	.long 1
	.section .r, "a"
	.long 2
	.section .q, "a"
	.long 3
	.section .p, "a"
	.long 4
