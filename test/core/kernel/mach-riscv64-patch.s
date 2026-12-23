# CRS23 A5: the same after mprotect has let it: rv64i runs the new instruction and ends with 7; the core's code is the old one, so it traps
# exit: 7
	.text
	.globl	_start
 _start:	la	a0, f
	li	t0, -4096
	and	a0, a0, t0
	li	a1, 4096
	li	a2, 7
	li	a7, 226
	ecall
	bnez	a0, 9f
	la	t0, f
	li	t1, 0x00700513
	sw	t1, 0(t0)
	call	f
9:
	li	a7, 94
	ecall

	.p2align 2
f:	.option push
	.option norvc
	li	a0, 3
	.option pop
	ret
