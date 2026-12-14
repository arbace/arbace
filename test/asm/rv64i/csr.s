# rv64i's program (RV7): Zicsr's user CSRs: fflags, frm and fcsr by csrrw, csrrs, csrrc and their immediate forms; instret
# and cycle (one an instruction), time (never back), self-checking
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
	csrr	a0, fcsr
	CHECK	a0, 0, 1
	fsrmi	a1, 3
	CHECK	a1, 0, 2
	csrr	a0, frm
	CHECK	a0, 3, 3
	csrr	a0, fcsr
	CHECK	a0, 0x60, 4
	csrwi	fflags, 0x15
	csrr	a0, fcsr
	CHECK	a0, 0x75, 5
	csrrs	a0, fflags, zero
	CHECK	a0, 0x15, 6
	csrrci	a0, fflags, 1
	CHECK	a0, 0x15, 7
	frflags	a1
	CHECK	a1, 0x14, 8
	li	t0, 4
	csrrc	a0, fflags, t0
	frflags	a1
	CHECK	a1, 0x10, 9
	li	t0, 0xffffffff
	csrw	fcsr, t0
	csrr	a0, fcsr
	CHECK	a0, 0xff, 10
	frrm	a0
	CHECK	a0, 7, 11
	csrrwi	a0, frm, 2
	CHECK	a0, 7, 12
	frcsr	a0
	CHECK	a0, 0x5f, 13
	csrw	fflags, zero
	frcsr	a0
	CHECK	a0, 0x40, 14
	li	t0, 0x81
	csrrs	a0, fcsr, t0
	CHECK	a0, 0x40, 15
	frcsr	a0
	CHECK	a0, 0xc1, 16
	csrrsi	a0, frm, 1
	frrm	a0
	CHECK	a0, 7, 17
	fsflags	a0, zero
	CHECK	a0, 1, 18
	fscsr	zero
	rdinstret	a0
	rdinstret	a1
	sub	a2, a1, a0
	CHECK	a2, 1, 19
	rdcycle	a0
	nop
	nop
	rdcycle	a1
	sub	a2, a1, a0
	CHECK	a2, 3, 20
	rdtime	a0
	li	t0, 1000
2:	addi	t0, t0, -1
	bnez	t0, 2b
	rdtime	a1
	sltu	a2, a1, a0
	CHECK	a2, 0, 21
	csrr	a0, instret
	csrr	a1, 0xc02
	sub	a2, a1, a0
	CHECK	a2, 1, 22
	j	pass
