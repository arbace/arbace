# a call that is the last instruction of its section: the callee reads its return address
# exit: 10
	.text
	.globl _start
_start:	la	t1, main
	c.jalr	t1
	.section .zz,"ax",@progbits
	.p2align 4
	.globl main
main:	la	t0, _start
	sub	a0, ra, t0
	li	a7, 94
	ecall
