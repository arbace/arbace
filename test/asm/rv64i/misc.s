# rv64i's program (RV7): the fences (no-ops for one hart, no cache model) and a system call's result (getpid), self-checking
# exit: 0
# stdout: "ok\n"
# with: lib/check.s
# CHECK REG, VALUE, N: check N fails (lib/check.s's fail: "FAIL N", exit N) unless REG holds VALUE; t5 used
	.macro	CHECK reg, val, n
	li	t5, \val
	beq	\reg, t5, 1f
	li	a0, \n
	j	fail
1:
	.endm
	.text
	.globl	_start
_start:
	fence
	fence	rw, w
	fence	r, rw
	fence	iorw, iorw
	fence.tso
	fence.i
	li	a7, 172
	ecall
	sltu	a1, zero, a0
	CHECK	a1, 1, 1
	li	a7, 178
	ecall
	sltu	a1, zero, a0
	CHECK	a1, 1, 2
	li	a7, 9999
	ecall
	CHECK	a0, -38, 3
	j	pass
