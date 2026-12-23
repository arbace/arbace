# CRS23 A5: a call through a register, to a place only the memory says: what one of the functions there writes and the one called leaves
# alone is still the caller's (doc/core/SPEC.md §44.6).
# exit: 5
	.text
	.globl	_start
_start:
	la	s0, table
	ld	s0, 0(s0)
	li	s1, 5
	jalr	s0
	mv	a0, s1
	li	a7, 94
	ecall
	.globl	leaves, writes
leaves:	add	a1, a1, a1
	ret
writes:	li	s1, 9
	ret
	.data
	.p2align 3
table:	.quad	leaves, writes
