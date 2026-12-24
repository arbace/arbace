# crt-wait-1224 (doc/core/SPEC.md §44.13): mknodat, the generic table's 33, which musl's mkfifo and mknod make (crt-fifo-1223): a FIFO made, there
# already the second time (EEXIST), a mode of no kind (EINVAL), the FIFO unlinked, and
# then gone. The exit's status is the first that is wrong.
# exit: 0
	.text
	.globl	_start
_start:	li	a0, -100
	la	a1, path
	li	a2, 0x1180
	li	a3, 0
	li	a7, 33
	ecall
	li	s1, 1
	bnez	a0, out
	li	a0, -100
	la	a1, path
	li	a2, 0x1180
	li	a3, 0
	li	a7, 33
	ecall
	li	s1, 2
	li	t0, -17
	bne	a0, t0, out
	li	a0, -100
	la	a1, path
	li	a2, 0x7000
	li	a3, 0
	li	a7, 33
	ecall
	li	s1, 3
	li	t0, -22
	bne	a0, t0, out
	li	a0, -100
	la	a1, path
	li	a2, 0
	li	a7, 35
	ecall
	li	s1, 4
	bnez	a0, out
	li	a0, -100
	la	a1, path
	li	a2, 0
	li	a7, 35
	ecall
	li	s1, 5
	li	t0, -2
	bne	a0, t0, out
	li	s1, 0
out:	mv	a0, s1
	li	a7, 93
	ecall
	.section .rodata
path:	.asciz	"mach-riscv64-mknodat.tmp"
