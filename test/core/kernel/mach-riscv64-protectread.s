# CRS23 A5: the kernel asked to write where the program has made its own data read-only, then the program itself: rv64i ends with 139 (doc/core/SPEC.md §44.6)
# exit: 139
	.text
	.globl	_start
_start:	la	s0, page
	mv	a0, s0
	li	a1, 4096
	li	a2, 1
	li	a7, 226
	ecall
	bnez	a0, 1f
	mv	a1, s0			# the kernel refuses to write there too
	li	a0, 0
	li	a2, 8
	li	a7, 63
	ecall
	mv	s1, a0
	sd	zero, 0(s0)
	li	a0, 7
1:	li	a7, 93
	ecall
	.data
	.balign 4096
page:	.zero	8192
