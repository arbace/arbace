# Our own, for gld-check: a thread-local object.
	.text
	.globl _start
_start:	leaq x@tpoff(%rax), %rcx
	.section .tdata,"awT",@progbits
	.globl x
x:	.long 5
