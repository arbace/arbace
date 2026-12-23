# CRS23 row 12 (doc/core/SPEC.md §44.6): mach-riscv64-noexec.s by a number that memory holds: rv64i ends with 139
# exit: 139
	.text
	.globl	_start
_start:	li	s4, 1
	la	a0, _start
	li	t0, -4096
	and	a0, a0, t0
	li	a1, 0x1000
	li	a2, 1
	la	t0, number
	ld	a7, 0(t0)
	ecall
	bnez	a0, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s4
	li	a7, 93
	ecall
	.data
	.p2align	3
number:	.dword	226
