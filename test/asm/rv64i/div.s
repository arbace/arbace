# rv64i's program (RV7): M's divisions and remainders, by zero and on overflow as the ISA states (§13.2), self-checking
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
	li	a1, 7
	div	a2, a0, a1
	CHECK	a2, 14, 1
	rem	a2, a0, a1
	CHECK	a2, 2, 2
	li	a0, -100
	div	a2, a0, a1
	CHECK	a2, -14, 3
	rem	a2, a0, a1
	CHECK	a2, -2, 4
	li	a0, 100
	li	a1, -7
	div	a2, a0, a1
	CHECK	a2, -14, 5
	rem	a2, a0, a1
	CHECK	a2, 2, 6
	li	a1, 0
	div	a2, a0, a1
	CHECK	a2, -1, 7
	divu	a2, a0, a1
	CHECK	a2, -1, 8
	rem	a2, a0, a1
	CHECK	a2, 100, 9
	remu	a2, a0, a1
	CHECK	a2, 100, 10
	li	a0, 0x8000000000000000
	li	a1, -1
	div	a2, a0, a1
	CHECK	a2, 0x8000000000000000, 11
	rem	a2, a0, a1
	CHECK	a2, 0, 12
	li	a0, -1
	li	a1, 2
	divu	a2, a0, a1
	CHECK	a2, 0x7fffffffffffffff, 13
	li	a1, 10
	remu	a2, a0, a1
	CHECK	a2, 5, 14
	li	a0, 0x80000000
	li	a1, -1
	divw	a2, a0, a1
	CHECK	a2, -2147483648, 15
	remw	a2, a0, a1
	CHECK	a2, 0, 16
	li	a0, 0x100000064
	li	a1, 7
	divw	a2, a0, a1
	CHECK	a2, 14, 17
	remw	a2, a0, a1
	CHECK	a2, 2, 18
	li	a0, -1
	li	a1, 2
	divuw	a2, a0, a1
	CHECK	a2, 0x7fffffff, 19
	li	a1, 0
	divuw	a2, a0, a1
	CHECK	a2, -1, 20
	divw	a2, a0, a1
	CHECK	a2, -1, 21
	li	a0, 0x180000005
	remuw	a2, a0, a1
	CHECK	a2, -2147483643, 22
	remw	a2, a0, a1
	CHECK	a2, -2147483643, 23
	li	a1, 0x100000000
	divw	a2, a0, a1
	CHECK	a2, -1, 24
	j	pass
