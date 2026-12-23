# CRS23 A5: a store into code that the file itself maps for writing: rv64i runs the new instruction and ends with 7; the core's code is the old
# one, so it traps
# exit: 7
	.text
	.globl	_start
 _start:	la	t2, f
	li	t1, 0x00700513
	sw	t1, 0(t2)
	call	f
	li	a7, 94
	ecall

	.section .jit,"awx",@progbits
	.p2align 2
	.option norvc
	.globl f
f:	addi	a0, zero, 3
	ret
