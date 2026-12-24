# CRS23 A5: two pages made read-only, the first mapped anew over and written, then the second: rv64i ends with 139 (doc/core/SPEC.md §44.6)
# exit: 139
	.text
	.globl	_start
_start:	li	a0, 0			# two pages of the program's own
	li	a1, 0x2000
	li	a2, 3
	li	a3, 0x22
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	mv	s0, a0
	li	s1, 0x1000
	mv	a0, s0
	li	a1, 0x2000
	li	a2, 1
	li	a7, 226
	ecall
	mv	a0, s0
	mv	a1, s1
	li	a2, 3
	li	a3, 0x32
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	sd	s0, 8(s0)
	add	t0, s0, s1
	sd	s0, 0(t0)
	li	a0, 7
	li	a7, 93
	ecall
