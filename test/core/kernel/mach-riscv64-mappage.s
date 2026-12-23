# CRS23 A5: a mapping of one byte at the start of the page that holds code 16 bytes in: the kernel takes the whole page and rv64i ends with 139
# exit: 139
	.text
	.globl	_start
 _start:	la	a0, f
	li	t2, -4096
	and	a0, a0, t2
	li	a1, 1
	li	a2, 3
	li	a3, 0x32
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	call	f
	li	a7, 94
	ecall

	.section .jit,"awx",@progbits
	.zero	0
	.p2align 2
	.option norvc
	.word	0,0,0,0
	.globl f
f:	addi	a0, zero, 3
	ret
