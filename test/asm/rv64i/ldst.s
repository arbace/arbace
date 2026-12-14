# rv64i's program (RV7): the loads (sign and zero extension) and stores, negative and misaligned offsets (Linux emulates a
# misaligned scalar access), self-checking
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
	lla	t0, buf
	lb	a0, 0(t0)
	CHECK	a0, -1, 1
	lbu	a0, 0(t0)
	CHECK	a0, 255, 2
	lh	a0, 0(t0)
	CHECK	a0, -4353, 3
	lhu	a0, 0(t0)
	CHECK	a0, 0xeeff, 4
	lw	a0, 0(t0)
	CHECK	a0, -857870593, 5
	lwu	a0, 0(t0)
	CHECK	a0, 3437096703, 6
	ld	a0, 0(t0)
	CHECK	a0, 0x8899aabbccddeeff, 7
	lb	a0, 7(t0)
	CHECK	a0, -120, 8
	ld	a0, 1(t0)
	CHECK	a0, 0x778899aabbccddee, 9
	lh	a0, 7(t0)
	CHECK	a0, 30600, 10
	lw	a0, 6(t0)
	CHECK	a0, 1719109785, 11
	addi	t1, t0, 8
	ld	a0, -8(t1)
	CHECK	a0, 0x8899aabbccddeeff, 12
	lla	t2, scratch
	li	a1, -1
	sd	a1, 0(t2)
	sd	a1, 8(t2)
	sb	zero, 0(t2)
	ld	a0, 0(t2)
	CHECK	a0, 0xffffffffffffff00, 13
	li	a1, 0x1234
	sh	a1, 2(t2)
	ld	a0, 0(t2)
	CHECK	a0, 0xffffffff1234ff00, 14
	li	a1, 0x89abcdef
	sw	a1, 4(t2)
	ld	a0, 0(t2)
	CHECK	a0, 0x89abcdef1234ff00, 15
	li	a1, 0x0102030405060708
	sd	a1, 3(t2)
	ld	a0, 0(t2)
	CHECK	a0, 0x040506070834ff00, 16
	ld	a0, 8(t2)
	CHECK	a0, 0xffffffffff010203, 17
	sw	a1, -4(t1)
	lwu	a0, 4(t0)
	CHECK	a0, 0x05060708, 18
	j	pass

	.data
	.p2align	3
buf:	.dword	0x8899aabbccddeeff, 0x0011223344556677
scratch:	.dword	0, 0
