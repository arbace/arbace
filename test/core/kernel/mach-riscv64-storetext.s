# CRS23 A5: a store into the program's own text, which is not to be written: rv64i ends with 139
# exit: 139
	.text
	.globl	_start
 _start:	la	t0, _start
	sw	zero, 0(t0)
	li	a0, 7
	li	a7, 94
	ecall

