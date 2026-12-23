# CRS23 A5: a function that comes back somewhere else than after its call: refused where it does so (doc/core/SPEC.md §44.6), by name.
# rv64i ends with 3.
# exit: 3
	.text
	.globl	_start
_start:
	call	away
	li	a0, 1
	j	9f
	li	a0, 3
9:	li	a7, 94
	ecall
away:	addi	ra, ra, 4
	ret
