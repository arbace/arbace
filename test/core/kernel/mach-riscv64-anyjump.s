# CRS23 A5: a call through a register to a place in a function that nothing names: rv64i goes on there and ends with 5, the core traps by name
# exit: 5
	.text
	.globl	_start
_start:	la t1, f
	addi t1, t1, 4
	li a0, 1
	ld a1, n
	add t1, t1, a1
	jalr t1
	addi a0, a0, 1
	li	a7, 94
	ecall

	.data
	.p2align 3
n:	.quad 0
	.text
	.option norvc
f:	nop
	li a0, 4
	ret
