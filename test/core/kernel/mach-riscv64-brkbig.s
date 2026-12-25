# asm-large-1225 (doc/core/SPEC.md §46.10): the break moved 200 MiB past where it starts (past 128 MiB; Linux's RLIMIT_DATA unlimited): the new break is
# the one asked for, and its first and last bytes hold what is stored there, 9 and 9
# exit: 18
	.text
	.globl	_start
_start:
	li	a0, 0
	li	a7, 214
	ecall
	mv	s0, a0
	li	t0, 209715200
	add	s1, s0, t0
	mv	a0, s1
	li	a7, 214
	ecall
	bne	a0, s1, 1f
	li	t1, 9
	sb	t1, -1(s1)
	sb	t1, 0(s0)
	lbu	a0, -1(s1)
	lbu	t2, 0(s0)
	add	a0, a0, t2
	li	a7, 93
	ecall
1:	li	a0, 1
	li	a7, 93
	ecall
