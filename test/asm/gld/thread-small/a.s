# Our own, for gld-check: no alignment, and one of four.
	.text
	.globl _start
_start:	leaq c@tpoff(%rax), %rcx
	leaq d2@tpoff(%rax), %rcx
	ret
	.section .tdata,"awT",@progbits
	.byte 9
c:	.byte 5
	.section .tbss,"awT",@nobits
	.balign 4
d2:	.zero 8
	.section .rodata
	.byte 1
	.data
	.byte 3
