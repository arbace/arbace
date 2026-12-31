# Our own, for gld-check: zeros alone.
	.text
	.globl _start
_start:	leaq d@tpoff(%rax), %rcx
	ret
	.section .tbss,"awT",@nobits
	.balign 32
d:	.zero 8
	.data
	.byte 3
