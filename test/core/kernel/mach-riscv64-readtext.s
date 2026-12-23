# CRS23 A5: a system call that would write into the text, a read of 4 bytes of standard input to it: the kernel answers EFAULT and the program
# ends with 14; the core traps by name
# exit: 14
	.text
	.globl	_start
_start:	li	a0, 0
	la	a1, f
	li	a2, 4
	li	a7, 63
	ecall
	neg	a0, a0
	li	a7, 94
	ecall
	.p2align 2
f:	ret
