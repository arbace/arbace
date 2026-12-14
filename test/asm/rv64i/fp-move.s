# rv64i's program (RV7): F and D's loads, stores and moves, the sign injections and NaN-boxing (no arithmetic: rv7-fp's),
# self-checking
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
	lla	t0, fdata
	flw	fa0, 0(t0)
	fmv.x.d	a0, fa0
	CHECK	a0, 0xffffffff3f800000, 1
	fmv.x.w	a0, fa0
	CHECK	a0, 0x3f800000, 2
	flw	fa1, 4(t0)
	fmv.x.w	a0, fa1
	CHECK	a0, -1069547520, 3
	fld	fa2, 8(t0)
	fmv.x.d	a0, fa2
	CHECK	a0, 0xc000000000000000, 4
	li	a1, 0x40490fdb
	fmv.w.x	fa3, a1
	fmv.x.d	a0, fa3
	CHECK	a0, 0xffffffff40490fdb, 5
	lla	t1, fout
	fsw	fa3, 0(t1)
	lwu	a0, 0(t1)
	CHECK	a0, 0x40490fdb, 6
	fsd	fa2, 8(t1)
	ld	a0, 8(t1)
	CHECK	a0, 0xc000000000000000, 7
	# a register not NaN-boxed reads as the canonical NaN in a single-precision operation, not in a move or a store
	li	a1, 0x3f800000
	fmv.d.x	fa4, a1
	fsgnj.s	fa5, fa4, fa4
	fmv.x.d	a0, fa5
	CHECK	a0, 0xffffffff7fc00000, 8
	fmv.x.w	a0, fa4
	CHECK	a0, 0x3f800000, 9
	fsw	fa4, 4(t1)
	lwu	a0, 4(t1)
	CHECK	a0, 0x3f800000, 10
	# the sign injections, S and D (fneg, fabs, fmv are their aliases)
	fsgnjn.s	fa5, fa0, fa0
	fmv.x.w	a0, fa5
	CHECK	a0, -1082130432, 11
	fsgnj.s	fa5, fa0, fa1
	fmv.x.w	a0, fa5
	CHECK	a0, -1082130432, 12
	fsgnjx.s	fa5, fa1, fa1
	fmv.x.w	a0, fa5
	CHECK	a0, 0x40400000, 13
	fabs.s	fa5, fa1
	fmv.x.w	a0, fa5
	CHECK	a0, 0x40400000, 14
	fneg.d	fa6, fa2
	fmv.x.d	a0, fa6
	CHECK	a0, 0x4000000000000000, 15
	fsgnjx.d	fa6, fa2, fa2
	fmv.x.d	a0, fa6
	CHECK	a0, 0x4000000000000000, 16
	fsgnj.d	fa6, fa6, fa2
	fmv.x.d	a0, fa6
	CHECK	a0, 0xc000000000000000, 17
	fmv.d	fa7, fa2
	fmv.x.d	a0, fa7
	CHECK	a0, 0xc000000000000000, 18
	j	pass

	.data
	.p2align	3
fdata:	.word	0x3f800000, 0xc0400000
	.dword	0xc000000000000000
fout:	.dword	0, 0
