# a weak name nobody defines, called, and its address in constants
	.text
	.globl _start
_start: call called@PLT
	.weak called
	.section .rodata, "a"
	.quad called
