# rv64i's program (RV7): RV64I's register-immediate operations, lui and auipc, self-checking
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
	li	a0, 100
	addi	a1, a0, -200
	CHECK	a1, -100, 1
	slti	a2, a1, 0
	CHECK	a2, 1, 2
	slti	a2, a0, 50
	CHECK	a2, 0, 3
	sltiu	a2, a1, 5
	CHECK	a2, 0, 4
	sltiu	a2, a0, 101
	CHECK	a2, 1, 5
	li	a0, 0xf0f0
	andi	a1, a0, 0xff
	CHECK	a1, 0xf0, 6
	ori	a1, a0, 0x0f
	CHECK	a1, 0xf0ff, 7
	xori	a1, a0, -1
	CHECK	a1, -0xf0f1, 8
	li	a0, 1
	slli	a1, a0, 63
	CHECK	a1, 0x8000000000000000, 9
	srli	a2, a1, 63
	CHECK	a2, 1, 10
	srai	a2, a1, 63
	CHECK	a2, -1, 11
	li	a0, 0x7fffffff
	addiw	a1, a0, 1
	CHECK	a1, -2147483648, 12
	li	a0, 0x80000000
	slliw	a1, a0, 1
	CHECK	a1, 0, 13
	li	a0, 1
	slliw	a1, a0, 31
	CHECK	a1, -2147483648, 14
	li	a0, -1
	srliw	a1, a0, 4
	CHECK	a1, 0x0fffffff, 15
	sraiw	a1, a0, 4
	CHECK	a1, -1, 16
	li	a0, 0x180000000
	sraiw	a1, a0, 1
	CHECK	a1, -1073741824, 17
	srliw	a1, a0, 1
	CHECK	a1, 0x40000000, 18
	lui	a0, 0x80000
	CHECK	a0, -2147483648, 19
	lui	a0, 0x12345
	CHECK	a0, 0x12345000, 20
2:	auipc	a0, 0
	lla	a1, 2b
	sub	a2, a0, a1
	CHECK	a2, 0, 21
3:	auipc	a0, 1
	lla	a1, 3b
	sub	a2, a0, a1
	CHECK	a2, 4096, 22
	addi	a0, zero, -2048
	CHECK	a0, -2048, 23
	addiw	a0, a0, 2047
	CHECK	a0, -1, 24
	slli	a0, a0, 0
	CHECK	a0, -1, 25
	j	pass
