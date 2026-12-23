# CRS23 A5: an atomic addition to .rodata, of 0: rv64i ends with 139
# exit: 139
	.text
	.globl	_start
 _start:	la	t1, r
	amoadd.d a0, zero, (t1)
	li	a7, 94
	ecall

	.section .rodata
	.p2align 3
r:	.quad 1
