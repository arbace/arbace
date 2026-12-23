# CRS23 row 12 (doc/core/SPEC.md §44.6): a page mmap gives with no permission, read: rv64i ends with 139
# exit: 139
	.text
	.globl	_start
_start:	li	s4, 1
	li	a0, 0
	li	a1, 0x1000
	li	a2, 0
	li	a3, 0x22
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	mv	s0, a0
	ld	t0, 0(s0)
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s4
	li	a7, 93
	ecall
