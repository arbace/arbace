# CRS23 row 12 (doc/core/SPEC.md §44.6): mprotect takes PROT_EXEC from the page of the code that runs: rv64i ends with 139 at the next instruction
# exit: 139
	.text
	.globl	_start
_start:	li	s4, 1
	la	a0, _start
	li	t0, -4096
	and	a0, a0, t0
	li	a1, 0x1000
	li	a2, 1
	li	a7, 226
	ecall
	bnez	a0, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s4
	li	a7, 93
	ecall
