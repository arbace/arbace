# CRS23 row 12 (doc/core/SPEC.md §44.6): code made while the program runs: a ret written into a page, mprotect makes it executable, a call to it (no fence.i, which the lowering refuses); rv64i returns and ends with 0
# exit: 0
	.text
	.globl	_start
_start:	li	s4, 1
	li	a0, 0
	li	a1, 0x1000
	li	a2, 3
	li	a3, 0x22
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	mv	s0, a0
	li	t0, 0x00008067		# ret
	sw	t0, 0(s0)
	mv	a0, s0
	li	a1, 0x1000
	li	a2, 5
	li	a7, 226
	ecall
	bnez	a0, fail
	jalr	s0
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s4
	li	a7, 93
	ecall
