# rv64i's program (RV7): RV64I's register-register operations, the shifts' amounts masked, self-checking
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
	li	a0, 7
	li	a1, -3
	add	a2, a0, a1
	CHECK	a2, 4, 1
	sub	a2, a0, a1
	CHECK	a2, 10, 2
	sub	a2, a1, a0
	CHECK	a2, -10, 3
	slt	a2, a1, a0
	CHECK	a2, 1, 4
	sltu	a2, a1, a0
	CHECK	a2, 0, 5
	sltu	a2, zero, a0
	CHECK	a2, 1, 6
	li	a0, 0x0ff0
	li	a1, 0x00ff
	xor	a2, a0, a1
	CHECK	a2, 0x0f0f, 7
	or	a2, a0, a1
	CHECK	a2, 0x0fff, 8
	and	a2, a0, a1
	CHECK	a2, 0x00f0, 9
	li	a0, 1
	li	a1, 67
	sll	a2, a0, a1
	CHECK	a2, 8, 10
	li	a0, -16
	li	a1, 2
	srl	a2, a0, a1
	CHECK	a2, 0x3ffffffffffffffc, 11
	sra	a2, a0, a1
	CHECK	a2, -4, 12
	li	a0, 0x7fffffff
	li	a1, 1
	addw	a2, a0, a1
	CHECK	a2, -2147483648, 13
	li	a0, 0
	subw	a2, a0, a1
	CHECK	a2, -1, 14
	li	a0, 0x100000000
	subw	a2, a0, a1
	CHECK	a2, -1, 15
	li	a0, 1
	li	a1, 33
	sllw	a2, a0, a1
	CHECK	a2, 2, 16
	li	a0, -1
	li	a1, 36
	srlw	a2, a0, a1
	CHECK	a2, 0x0fffffff, 17
	sraw	a2, a0, a1
	CHECK	a2, -1, 18
	li	a0, 0x80000000
	li	a1, 31
	sraw	a2, a0, a1
	CHECK	a2, -1, 19
	srlw	a2, a0, a1
	CHECK	a2, 1, 20
	li	a1, 64
	sra	a2, a0, a1
	CHECK	a2, 0x80000000, 21
	j	pass
