# rv64i's program (doc/asm/RISCV64-SURVEY.md, "As built: RV7, floating point"): NaN-boxing as the ISA manual's D chapter defines
# it: flw and fmv.w.x box (the upper 32 bits all ones), fsw and fmv.x.w take the low 32 bits as they are (fmv.x.w sign-extends),
# a single operand not properly boxed reads as the canonical NaN (arithmetic, fclass, fsgnj, fcvt.d.s, fmin), fld and fsd move
# the 64 bits; every single result boxed; the exit status 0, or the number of the failing step
# exit: 0
	.text
	.globl	_start
_start:
	# 1: fmv.w.x boxes the integer's low half; fmv.x.w sign-extends it
	li	s4, 1
	li	t0, 0x12345678bf800000
	fmv.w.x	ft0, t0
	fmv.x.d	t1, ft0
	li	t2, 0xffffffffbf800000
	bne	t1, t2, fail
	fmv.x.w	t1, ft0
	bne	t1, t2, fail
	li	t0, 0x3f800000
	fmv.w.x	ft0, t0
	fmv.x.w	t1, ft0
	bne	t1, t0, fail
	# 2: flw boxes; fsw stores the low 32 bits of an unboxed register as they are
	li	s4, 2
	la	t0, words
	flw	ft0, 0(t0)
	fmv.x.d	t1, ft0
	li	t2, 0xffffffff40490fdb
	bne	t1, t2, fail
	li	t3, 0x00000000c0000000
	fmv.d.x	ft1, t3
	fsw	ft1, 4(t0)
	lwu	t1, 4(t0)
	li	t2, 0xc0000000
	bne	t1, t2, fail
	# 3: an unboxed single (1.0 with a zero upper half) is the canonical NaN: fadd.s gives the canonical NaN, no NV
	li	s4, 3
	fsflags	zero
	li	t0, 0x000000003f800000
	fmv.d.x	ft0, t0
	fadd.s	ft1, ft0, ft0
	fmv.x.d	t1, ft1
	li	t2, 0xffffffff7fc00000
	bne	t1, t2, fail
	frflags	t1
	bnez	t1, fail
	# 4: fclass.s of it: a quiet NaN (bit 9); fmv.x.w its low half as it is
	li	s4, 4
	fclass.s	t1, ft0
	li	t2, 0x200
	bne	t1, t2, fail
	fmv.x.w	t1, ft0
	li	t2, 0x3f800000
	bne	t1, t2, fail
	# 5: fsgnjn.s of it with itself: the canonical NaN's magnitude with the inverted sign of the canonical NaN, boxed
	li	s4, 5
	fsgnjn.s	ft1, ft0, ft0
	fmv.x.d	t1, ft1
	li	t2, 0xffffffffffc00000
	bne	t1, t2, fail
	# 6: fcvt.d.s of it: the canonical double NaN
	li	s4, 6
	fcvt.d.s	ft1, ft0
	fmv.x.d	t1, ft1
	li	t2, 0x7ff8000000000000
	bne	t1, t2, fail
	# 7: fmin.s of it and 2.0: 2.0 (minimumNumber), boxed
	li	s4, 7
	li	t0, 0x40000000
	fmv.w.x	ft1, t0
	fmin.s	ft2, ft0, ft1
	fmv.x.d	t1, ft2
	li	t2, 0xffffffff40000000
	bne	t1, t2, fail
	# 8: a register boxed but for one bit of its upper half is not boxed
	li	s4, 8
	li	t0, 0xfffffffe3f800000
	fmv.d.x	ft0, t0
	feq.s	t1, ft0, ft0
	bnez	t1, fail
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft0, t0
	feq.s	t1, ft0, ft0
	li	t2, 1
	bne	t1, t2, fail
	# 9: fcvt.s.d's result and a single's arithmetic result are boxed
	li	s4, 9
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft0, t0
	fcvt.s.d	ft1, ft0
	fmv.x.d	t1, ft1
	li	t2, 0xffffffff3f800000
	bne	t1, t2, fail
	fadd.s	ft2, ft1, ft1
	fmv.x.d	t1, ft2
	li	t2, 0xffffffff40000000
	bne	t1, t2, fail
	# 10: fld and fsd move 64 bits, a single's register as it is
	li	s4, 10
	la	t0, dwords
	fld	ft0, 0(t0)
	fsd	ft0, 8(t0)
	ld	t1, 8(t0)
	li	t2, 0x00000000deadbeef
	bne	t1, t2, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:
	mv	a0, s4
	li	a7, 93
	ecall

	.data
	.p2align	3
words:
	.word	0x40490fdb, 0
dwords:
	.dword	0x00000000deadbeef, 0
