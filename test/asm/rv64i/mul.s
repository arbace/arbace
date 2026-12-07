# rv64i's program (RV7): M's multiplications, self-checking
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
	li	a0, -123456789123
	li	a1, 987654321987
	mul	a2, a0, a1
	CHECK	a2, 346971251534834359, 1
	mulh	a2, a0, a1
	CHECK	a2, -6610, 2
	mulhu	a2, a0, a1
	CHECK	a2, 987654315377, 3
	mulhsu	a2, a0, a1
	CHECK	a2, -6610, 4
	li	a0, -5
	li	a1, -7
	mulhu	a2, a0, a1
	CHECK	a2, -12, 5
	mulh	a2, a0, a1
	CHECK	a2, 0, 6
	mulhsu	a2, a0, a1
	CHECK	a2, -5, 7
	mul	a2, a0, a1
	CHECK	a2, 35, 8
	li	a0, 0x12345678
	li	a1, 0x9abcdef
	mulw	a2, a0, a1
	CHECK	a2, -498937336, 9
	li	a0, -3
	li	a1, 0x7fffffff
	mulw	a2, a0, a1
	CHECK	a2, -2147483645, 10
	li	a0, 0x8000000000000000
	li	a1, -1
	mulh	a2, a0, a1
	CHECK	a2, 0, 11
	mul	a2, a0, a1
	CHECK	a2, 0x8000000000000000, 12
	j	pass
