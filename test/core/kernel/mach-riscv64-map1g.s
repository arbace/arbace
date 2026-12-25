# asm-large-1225 (doc/core/SPEC.md §46.10): a mapping of 1 GiB, never touched, given back: both succeed, as on Linux (its overcommit takes 1 GiB untouched)
# exit: 7
	.text
	.globl	_start
_start:
	li	a0, 0
	li	a1, 0x40000000
	li	a2, 3
	li	a3, 0x22
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	li	t0, -4096
	bgeu	a0, t0, 1f
	mv	s0, a0
	li	a1, 0x40000000
	li	a7, 215
	ecall
	bnez	a0, 1f
	li	a0, 7
	li	a7, 93
	ecall
1:	li	a0, 1
	li	a7, 93
	ecall
