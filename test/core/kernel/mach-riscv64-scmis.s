# CRS23 A5: a store-conditional at an address that is no multiple of its size, which rv64i ends with 135
# exit: 135
	.text
	.globl	_start
_start:	la t1, n
	sc.w zero, a0, (t1)
	li a0, 3
	li	a7, 94
	ecall

	.data
	.p2align 3
	.byte 0
n:	.quad 65
