# rv64i's program (RV7): A's LR/SC (a success, a failure with no reservation, at another address, after a system call: the
# trap's return breaks the reservation, as Linux's does) and every AMO, W and D, with their aq/rl forms, self-checking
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
	lla	t0, cell
	li	a0, 5
	sd	a0, 0(t0)
	lr.d	a1, (t0)
	CHECK	a1, 5, 1
	li	a2, 9
	sc.d	a3, a2, (t0)
	CHECK	a3, 0, 2
	ld	a4, 0(t0)
	CHECK	a4, 9, 3
	sc.d	a3, a0, (t0)
	CHECK	a3, 1, 4
	ld	a4, 0(t0)
	CHECK	a4, 9, 5
	lr.d.aq	a1, (t0)
	li	a7, 172
	ecall
	sc.d.rl	a3, a0, (t0)
	CHECK	a3, 1, 6
	lr.d.aqrl	a1, (t0)
	addi	t1, t0, 8
	sc.d	a3, a0, (t1)
	CHECK	a3, 1, 7
	lr.d	a1, (t0)
	sc.d.aqrl	a3, a0, (t0)
	CHECK	a3, 0, 8
	lla	t1, wcell
	li	a0, 0x80000000
	sw	a0, 0(t1)
	lr.w	a1, (t1)
	CHECK	a1, -2147483648, 9
	li	a2, 0x7fffffff
	sc.w	a3, a2, (t1)
	CHECK	a3, 0, 10
	lw	a4, 0(t1)
	CHECK	a4, 0x7fffffff, 11
	lr.w.aq	a1, (t1)
	sc.w.rl	a3, a2, (t1)
	CHECK	a3, 0, 12
	lr.w.aqrl	a1, (t1)
	sc.w.aqrl	a3, a2, (t1)
	CHECK	a3, 0, 13
	# the AMOs, D: the old value in rd, the result in memory
	li	a0, 10
	sd	a0, 0(t0)
	li	a2, 3
	amoadd.d	a1, a2, (t0)
	CHECK	a1, 10, 20
	ld	a4, 0(t0)
	CHECK	a4, 13, 21
	li	a2, -1
	amoswap.d.aq	a1, a2, (t0)
	CHECK	a1, 13, 22
	li	a2, 0xff
	amoand.d.rl	a1, a2, (t0)
	CHECK	a1, -1, 23
	li	a2, 0xf00
	amoor.d.aqrl	a1, a2, (t0)
	CHECK	a1, 0xff, 24
	li	a2, 0xff0
	amoxor.d	a1, a2, (t0)
	CHECK	a1, 0xfff, 25
	ld	a4, 0(t0)
	CHECK	a4, 0xf, 26
	li	a2, -5
	amomin.d	a1, a2, (t0)
	ld	a4, 0(t0)
	CHECK	a4, -5, 27
	li	a2, 3
	amomax.d	a1, a2, (t0)
	CHECK	a1, -5, 28
	ld	a4, 0(t0)
	CHECK	a4, 3, 29
	li	a2, -1
	amominu.d	a1, a2, (t0)
	ld	a4, 0(t0)
	CHECK	a4, 3, 30
	amomaxu.d	a1, a2, (t0)
	ld	a4, 0(t0)
	CHECK	a4, -1, 31
	amoadd.d	zero, a2, (t0)
	ld	a4, 0(t0)
	CHECK	a4, -2, 32
	# W: the old value sign-extended, the word's neighbour untouched
	li	a0, -1
	sd	a0, 0(t1)
	li	a0, 0x7fffffff
	sw	a0, 0(t1)
	li	a2, 1
	amoadd.w	a1, a2, (t1)
	CHECK	a1, 0x7fffffff, 40
	lw	a4, 0(t1)
	CHECK	a4, -2147483648, 41
	amominu.w	a1, a2, (t1)
	CHECK	a1, -2147483648, 42
	lw	a4, 0(t1)
	CHECK	a4, 1, 43
	li	a2, -2
	amomax.w.aq	a1, a2, (t1)
	lw	a4, 0(t1)
	CHECK	a4, 1, 44
	amomin.w.rl	a1, a2, (t1)
	lwu	a4, 0(t1)
	CHECK	a4, 0xfffffffe, 45
	li	a2, 5
	amomaxu.w.aqrl	a1, a2, (t1)
	CHECK	a1, -2, 46
	lwu	a4, 0(t1)
	CHECK	a4, 0xfffffffe, 47
	li	a2, 0x0f0f0f0f
	amoand.w	a1, a2, (t1)
	amoor.w	a1, a2, (t1)
	amoxor.w	a1, a2, (t1)
	CHECK	a1, 0x0f0f0f0f, 48
	lw	a4, 0(t1)
	CHECK	a4, 0, 49
	li	a2, 0x12345678
	amoswap.w	a1, a2, (t1)
	CHECK	a1, 0, 50
	ld	a4, 0(t1)
	CHECK	a4, 0xffffffff12345678, 51
	j	pass

	.data
	.p2align	3
cell:	.dword	0, 0
wcell:	.dword	0
