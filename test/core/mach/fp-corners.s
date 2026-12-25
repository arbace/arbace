# The corners rv64i's generated float programs leave (CRS23 A6's review, finding 1; doc/core/SPEC.md §45.3), one step each, the
# expected value written by hand from the RISC-V manual's F and D chapters: fmin and fmax of signed zeros (-0 below +0); the
# conversions to an integer of the infinities and NaN (saturated, NaN as the greatest, NV alone), in RTZ and RNE, and a negative
# word sign-extended; fclass of each special class; fcvt.s.d and fcvt.d.s of a sNaN (the canonical NaN and NV) and an overflow;
# fsqrt of +inf, a sNaN, a negative and -0; a sum's overflow (OF and NX) and inf - inf (NV); feq, flt and fle both ways and
# with NaNs; fsw and fsd of an unboxed cell; then fflags' accrual: NX then an exact
# operation (112), DZ then NX (113), and every flag set before an operation of each F and D kind (114). Singles are
# NaN-boxed. Then (115 to 178) the conversions to an integer of the floats one ulp below 2^31, 2^32, 2^63 and 2^64 in RTZ and RNE
# (fcvt.wu.d of the double below 2^32 is 0xffffffff in RTZ, but in RNE 2^32, saturated with NV), and (179 to 186) NaNs of a full payload, negative:
# fclass, fcvt.s.d and fcvt.d.s (the canonical NaN), and an integer conversion. The exit status 0, or the failing step's number
# exit: 0
	.option	arch, +m, +a, +f, +d, +c
	.text
	.globl	_start
_start:
	# 1: fmin.s of p0 and n0: n0
	li	s4, 1
	li	t0, 0xffffffff00000000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff80000000
	fmv.d.x	ft1, t0
	fsflags	zero
	fmin.s	ft3, ft0, ft1
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff80000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 2: fmin.s of n0 and p0: n0
	li	s4, 2
	li	t0, 0xffffffff80000000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff00000000
	fmv.d.x	ft1, t0
	fsflags	zero
	fmin.s	ft3, ft0, ft1
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff80000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 3: fmax.s of p0 and n0: p0
	li	s4, 3
	li	t0, 0xffffffff00000000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff80000000
	fmv.d.x	ft1, t0
	fsflags	zero
	fmax.s	ft3, ft0, ft1
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff00000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 4: fmax.s of n0 and p0: p0
	li	s4, 4
	li	t0, 0xffffffff80000000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff00000000
	fmv.d.x	ft1, t0
	fsflags	zero
	fmax.s	ft3, ft0, ft1
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff00000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 5: fmin.d of p0 and n0: n0
	li	s4, 5
	li	t0, 0x0
	fmv.d.x	ft0, t0
	li	t0, 0x8000000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	fmin.d	ft3, ft0, ft1
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x8000000000000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 6: fmin.d of n0 and p0: n0
	li	s4, 6
	li	t0, 0x8000000000000000
	fmv.d.x	ft0, t0
	li	t0, 0x0
	fmv.d.x	ft1, t0
	fsflags	zero
	fmin.d	ft3, ft0, ft1
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x8000000000000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 7: fmax.d of p0 and n0: p0
	li	s4, 7
	li	t0, 0x0
	fmv.d.x	ft0, t0
	li	t0, 0x8000000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	fmax.d	ft3, ft0, ft1
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 8: fmax.d of n0 and p0: p0
	li	s4, 8
	li	t0, 0x8000000000000000
	fmv.d.x	ft0, t0
	li	t0, 0x0
	fmv.d.x	ft1, t0
	fsflags	zero
	fmax.d	ft3, ft0, ft1
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 9: fcvt.w.s of pinf, rtz: saturated, NV
	li	s4, 9
	li	t0, 0xffffffff7f800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 10: fcvt.w.s of ninf, rtz: saturated, NV
	li	s4, 10
	li	t0, 0xffffffffff800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffff80000000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 11: fcvt.w.s of qnan, rtz: saturated, NV
	li	s4, 11
	li	t0, 0xffffffff7fc00000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 12: fcvt.w.s of pinf, rne: saturated, NV
	li	s4, 12
	li	t0, 0xffffffff7f800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 13: fcvt.w.s of ninf, rne: saturated, NV
	li	s4, 13
	li	t0, 0xffffffffff800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffff80000000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 14: fcvt.w.s of qnan, rne: saturated, NV
	li	s4, 14
	li	t0, 0xffffffff7fc00000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 15: fcvt.wu.s of pinf, rtz: saturated, NV
	li	s4, 15
	li	t0, 0xffffffff7f800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 16: fcvt.wu.s of ninf, rtz: saturated, NV
	li	s4, 16
	li	t0, 0xffffffffff800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 17: fcvt.wu.s of qnan, rtz: saturated, NV
	li	s4, 17
	li	t0, 0xffffffff7fc00000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 18: fcvt.wu.s of pinf, rne: saturated, NV
	li	s4, 18
	li	t0, 0xffffffff7f800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 19: fcvt.wu.s of ninf, rne: saturated, NV
	li	s4, 19
	li	t0, 0xffffffffff800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 20: fcvt.wu.s of qnan, rne: saturated, NV
	li	s4, 20
	li	t0, 0xffffffff7fc00000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 21: fcvt.l.s of pinf, rtz: saturated, NV
	li	s4, 21
	li	t0, 0xffffffff7f800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 22: fcvt.l.s of ninf, rtz: saturated, NV
	li	s4, 22
	li	t0, 0xffffffffff800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x8000000000000000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 23: fcvt.l.s of qnan, rtz: saturated, NV
	li	s4, 23
	li	t0, 0xffffffff7fc00000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 24: fcvt.l.s of pinf, rne: saturated, NV
	li	s4, 24
	li	t0, 0xffffffff7f800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 25: fcvt.l.s of ninf, rne: saturated, NV
	li	s4, 25
	li	t0, 0xffffffffff800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x8000000000000000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 26: fcvt.l.s of qnan, rne: saturated, NV
	li	s4, 26
	li	t0, 0xffffffff7fc00000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 27: fcvt.lu.s of pinf, rtz: saturated, NV
	li	s4, 27
	li	t0, 0xffffffff7f800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 28: fcvt.lu.s of ninf, rtz: saturated, NV
	li	s4, 28
	li	t0, 0xffffffffff800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 29: fcvt.lu.s of qnan, rtz: saturated, NV
	li	s4, 29
	li	t0, 0xffffffff7fc00000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 30: fcvt.lu.s of pinf, rne: saturated, NV
	li	s4, 30
	li	t0, 0xffffffff7f800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 31: fcvt.lu.s of ninf, rne: saturated, NV
	li	s4, 31
	li	t0, 0xffffffffff800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 32: fcvt.lu.s of qnan, rne: saturated, NV
	li	s4, 32
	li	t0, 0xffffffff7fc00000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 33: fcvt.w.s of -1: -1, sign-extended
	li	s4, 33
	li	t0, 0xffffffffbf800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 34: fcvt.w.d of pinf, rtz: saturated, NV
	li	s4, 34
	li	t0, 0x7ff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 35: fcvt.w.d of ninf, rtz: saturated, NV
	li	s4, 35
	li	t0, 0xfff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffff80000000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 36: fcvt.w.d of qnan, rtz: saturated, NV
	li	s4, 36
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 37: fcvt.w.d of pinf, rne: saturated, NV
	li	s4, 37
	li	t0, 0x7ff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 38: fcvt.w.d of ninf, rne: saturated, NV
	li	s4, 38
	li	t0, 0xfff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffff80000000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 39: fcvt.w.d of qnan, rne: saturated, NV
	li	s4, 39
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 40: fcvt.wu.d of pinf, rtz: saturated, NV
	li	s4, 40
	li	t0, 0x7ff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 41: fcvt.wu.d of ninf, rtz: saturated, NV
	li	s4, 41
	li	t0, 0xfff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 42: fcvt.wu.d of qnan, rtz: saturated, NV
	li	s4, 42
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 43: fcvt.wu.d of pinf, rne: saturated, NV
	li	s4, 43
	li	t0, 0x7ff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 44: fcvt.wu.d of ninf, rne: saturated, NV
	li	s4, 44
	li	t0, 0xfff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 45: fcvt.wu.d of qnan, rne: saturated, NV
	li	s4, 45
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 46: fcvt.l.d of pinf, rtz: saturated, NV
	li	s4, 46
	li	t0, 0x7ff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 47: fcvt.l.d of ninf, rtz: saturated, NV
	li	s4, 47
	li	t0, 0xfff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x8000000000000000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 48: fcvt.l.d of qnan, rtz: saturated, NV
	li	s4, 48
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 49: fcvt.l.d of pinf, rne: saturated, NV
	li	s4, 49
	li	t0, 0x7ff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 50: fcvt.l.d of ninf, rne: saturated, NV
	li	s4, 50
	li	t0, 0xfff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x8000000000000000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 51: fcvt.l.d of qnan, rne: saturated, NV
	li	s4, 51
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 52: fcvt.lu.d of pinf, rtz: saturated, NV
	li	s4, 52
	li	t0, 0x7ff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 53: fcvt.lu.d of ninf, rtz: saturated, NV
	li	s4, 53
	li	t0, 0xfff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 54: fcvt.lu.d of qnan, rtz: saturated, NV
	li	s4, 54
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 55: fcvt.lu.d of pinf, rne: saturated, NV
	li	s4, 55
	li	t0, 0x7ff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 56: fcvt.lu.d of ninf, rne: saturated, NV
	li	s4, 56
	li	t0, 0xfff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 57: fcvt.lu.d of qnan, rne: saturated, NV
	li	s4, 57
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 58: fcvt.w.d of -1: -1, sign-extended
	li	s4, 58
	li	t0, 0xbff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 59: fclass.s of ninf: 0x1
	li	s4, 59
	li	t0, 0xffffffffff800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.s	t4, ft0
	frflags	t3
	li	t5, 0x1
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 60: fclass.s of pinf: 0x80
	li	s4, 60
	li	t0, 0xffffffff7f800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.s	t4, ft0
	frflags	t3
	li	t5, 0x80
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 61: fclass.s of snan: 0x100
	li	s4, 61
	li	t0, 0xffffffff7f800001
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.s	t4, ft0
	frflags	t3
	li	t5, 0x100
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 62: fclass.s of qnan: 0x200
	li	s4, 62
	li	t0, 0xffffffff7fc00000
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.s	t4, ft0
	frflags	t3
	li	t5, 0x200
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 63: fclass.s of n0: 0x8
	li	s4, 63
	li	t0, 0xffffffff80000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.s	t4, ft0
	frflags	t3
	li	t5, 0x8
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 64: fclass.s of p0: 0x10
	li	s4, 64
	li	t0, 0xffffffff00000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.s	t4, ft0
	frflags	t3
	li	t5, 0x10
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 65: fclass.d of ninf: 0x1
	li	s4, 65
	li	t0, 0xfff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.d	t4, ft0
	frflags	t3
	li	t5, 0x1
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 66: fclass.d of pinf: 0x80
	li	s4, 66
	li	t0, 0x7ff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.d	t4, ft0
	frflags	t3
	li	t5, 0x80
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 67: fclass.d of snan: 0x100
	li	s4, 67
	li	t0, 0x7ff0000000000001
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.d	t4, ft0
	frflags	t3
	li	t5, 0x100
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 68: fclass.d of qnan: 0x200
	li	s4, 68
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.d	t4, ft0
	frflags	t3
	li	t5, 0x200
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 69: fclass.d of n0: 0x8
	li	s4, 69
	li	t0, 0x8000000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.d	t4, ft0
	frflags	t3
	li	t5, 0x8
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 70: fclass.d of p0: 0x10
	li	s4, 70
	li	t0, 0x0
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.d	t4, ft0
	frflags	t3
	li	t5, 0x10
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 71: fcvt.s.d of a sNaN: the canonical NaN, NV
	li	s4, 71
	li	t0, 0x7ff0000000000001
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.s.d	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff7fc00000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 72: fcvt.s.d of a qNaN: the canonical NaN, no flag
	li	s4, 72
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.s.d	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff7fc00000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 73: fcvt.s.d of +inf
	li	s4, 73
	li	t0, 0x7ff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.s.d	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff7f800000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 74: fcvt.s.d of the largest double: +inf, OF and NX
	li	s4, 74
	li	t0, 0x7fefffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.s.d	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff7f800000
	bne	t4, t5, fail
	li	t5, 5
	bne	t3, t5, fail
	# 75: fcvt.d.s of a sNaN: the canonical NaN, NV
	li	s4, 75
	li	t0, 0xffffffff7f800001
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.d.s	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x7ff8000000000000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 76: fcvt.d.s of -inf
	li	s4, 76
	li	t0, 0xffffffffff800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.d.s	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xfff0000000000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 77: fsqrt.s of pinf
	li	s4, 77
	li	t0, 0xffffffff7f800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fsqrt.s	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff7f800000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 78: fsqrt.s of snan
	li	s4, 78
	li	t0, 0xffffffff7f800001
	fmv.d.x	ft0, t0
	fsflags	zero
	fsqrt.s	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff7fc00000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 79: fsqrt.s of m1
	li	s4, 79
	li	t0, 0xffffffffbf800000
	fmv.d.x	ft0, t0
	fsflags	zero
	fsqrt.s	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff7fc00000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 80: fsqrt.s of n0
	li	s4, 80
	li	t0, 0xffffffff80000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fsqrt.s	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff80000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 81: fsqrt.d of pinf
	li	s4, 81
	li	t0, 0x7ff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fsqrt.d	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x7ff0000000000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 82: fsqrt.d of snan
	li	s4, 82
	li	t0, 0x7ff0000000000001
	fmv.d.x	ft0, t0
	fsflags	zero
	fsqrt.d	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x7ff8000000000000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 83: fsqrt.d of m1
	li	s4, 83
	li	t0, 0xbff0000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fsqrt.d	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x7ff8000000000000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 84: fsqrt.d of n0
	li	s4, 84
	li	t0, 0x8000000000000000
	fmv.d.x	ft0, t0
	fsflags	zero
	fsqrt.d	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x8000000000000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 85: fadd.s of the largest twice: +inf, OF and NX
	li	s4, 85
	li	t0, 0xffffffff7f7fffff
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff7f7fffff
	fmv.d.x	ft1, t0
	fsflags	zero
	fadd.s	ft3, ft0, ft1, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff7f800000
	bne	t4, t5, fail
	li	t5, 5
	bne	t3, t5, fail
	# 86: fsub.s of the largest and its negation: +inf, OF and NX
	li	s4, 86
	li	t0, 0xffffffff7f7fffff
	fmv.d.x	ft0, t0
	li	t0, 0xffffffffff7fffff
	fmv.d.x	ft1, t0
	fsflags	zero
	fsub.s	ft3, ft0, ft1, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff7f800000
	bne	t4, t5, fail
	li	t5, 5
	bne	t3, t5, fail
	# 87: fadd.s of +inf and -inf: the canonical NaN, NV
	li	s4, 87
	li	t0, 0xffffffff7f800000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffffff800000
	fmv.d.x	ft1, t0
	fsflags	zero
	fadd.s	ft3, ft0, ft1, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff7fc00000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 88: fadd.d of the largest twice: +inf, OF and NX
	li	s4, 88
	li	t0, 0x7fefffffffffffff
	fmv.d.x	ft0, t0
	li	t0, 0x7fefffffffffffff
	fmv.d.x	ft1, t0
	fsflags	zero
	fadd.d	ft3, ft0, ft1, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x7ff0000000000000
	bne	t4, t5, fail
	li	t5, 5
	bne	t3, t5, fail
	# 89: fsub.d of the largest and its negation: +inf, OF and NX
	li	s4, 89
	li	t0, 0x7fefffffffffffff
	fmv.d.x	ft0, t0
	li	t0, 0xffefffffffffffff
	fmv.d.x	ft1, t0
	fsflags	zero
	fsub.d	ft3, ft0, ft1, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x7ff0000000000000
	bne	t4, t5, fail
	li	t5, 5
	bne	t3, t5, fail
	# 90: fadd.d of +inf and -inf: the canonical NaN, NV
	li	s4, 90
	li	t0, 0x7ff0000000000000
	fmv.d.x	ft0, t0
	li	t0, 0xfff0000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	fadd.d	ft3, ft0, ft1, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x7ff8000000000000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 91: feq.s of one and one: 1
	li	s4, 91
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft1, t0
	fsflags	zero
	feq.s	t4, ft0, ft1
	frflags	t3
	li	t5, 0x1
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 92: feq.s of one and three: 0
	li	s4, 92
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff40400000
	fmv.d.x	ft1, t0
	fsflags	zero
	feq.s	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 93: feq.s of qnan and one: 0
	li	s4, 93
	li	t0, 0xffffffff7fc00000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft1, t0
	fsflags	zero
	feq.s	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 94: feq.s of snan and one: 0
	li	s4, 94
	li	t0, 0xffffffff7f800001
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft1, t0
	fsflags	zero
	feq.s	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 95: flt.s of one and three: 1
	li	s4, 95
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff40400000
	fmv.d.x	ft1, t0
	fsflags	zero
	flt.s	t4, ft0, ft1
	frflags	t3
	li	t5, 0x1
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 96: flt.s of three and one: 0
	li	s4, 96
	li	t0, 0xffffffff40400000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft1, t0
	fsflags	zero
	flt.s	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 97: flt.s of qnan and one: 0
	li	s4, 97
	li	t0, 0xffffffff7fc00000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft1, t0
	fsflags	zero
	flt.s	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 98: fle.s of one and one: 1
	li	s4, 98
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft1, t0
	fsflags	zero
	fle.s	t4, ft0, ft1
	frflags	t3
	li	t5, 0x1
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 99: fle.s of three and one: 0
	li	s4, 99
	li	t0, 0xffffffff40400000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft1, t0
	fsflags	zero
	fle.s	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 100: fle.s of one and qnan: 0
	li	s4, 100
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft0, t0
	li	t0, 0xffffffff7fc00000
	fmv.d.x	ft1, t0
	fsflags	zero
	fle.s	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 101: feq.d of one and one: 1
	li	s4, 101
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft0, t0
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	feq.d	t4, ft0, ft1
	frflags	t3
	li	t5, 0x1
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 102: feq.d of one and three: 0
	li	s4, 102
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft0, t0
	li	t0, 0x4008000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	feq.d	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 103: feq.d of qnan and one: 0
	li	s4, 103
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft0, t0
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	feq.d	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 104: feq.d of snan and one: 0
	li	s4, 104
	li	t0, 0x7ff0000000000001
	fmv.d.x	ft0, t0
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	feq.d	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 105: flt.d of one and three: 1
	li	s4, 105
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft0, t0
	li	t0, 0x4008000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	flt.d	t4, ft0, ft1
	frflags	t3
	li	t5, 0x1
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 106: flt.d of three and one: 0
	li	s4, 106
	li	t0, 0x4008000000000000
	fmv.d.x	ft0, t0
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	flt.d	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 107: flt.d of qnan and one: 0
	li	s4, 107
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft0, t0
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	flt.d	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 108: fle.d of one and one: 1
	li	s4, 108
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft0, t0
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	fle.d	t4, ft0, ft1
	frflags	t3
	li	t5, 0x1
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 109: fle.d of three and one: 0
	li	s4, 109
	li	t0, 0x4008000000000000
	fmv.d.x	ft0, t0
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	fle.d	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 110: fle.d of one and qnan: 0
	li	s4, 110
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft0, t0
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	fle.d	t4, ft0, ft1
	frflags	t3
	li	t5, 0x0
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 111: fsw stores a single's bits as the cell holds them, unboxed too; fsd the whole cell
	li	s4, 111
	la	t1, buf
	li	t0, 0x123456789abcdef0
	fmv.d.x	ft0, t0
	fsd	ft0, 0(t1)
	ld	t4, 0(t1)
	bne	t4, t0, fail
	fsw	ft0, 8(t1)
	lwu	t4, 8(t1)
	li	t5, 0x9abcdef0
	bne	t4, t5, fail
	# 112: NX, then an exact operation: NX stays
	li	s4, 112
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft0, t0
	li	t0, 0x4008000000000000
	fmv.d.x	ft1, t0
	fsflags	zero
	fdiv.d	ft3, ft0, ft1, rne
	fadd.d	ft3, ft0, ft0, rne
	frflags	t3
	li	t5, 1
	bne	t3, t5, fail
	# 113: DZ, then NX: both
	li	s4, 113
	fmv.d.x	ft2, zero
	fsflags	zero
	fdiv.d	ft3, ft0, ft2, rne
	fdiv.d	ft3, ft0, ft1, rne
	frflags	t3
	li	t5, 9
	bne	t3, t5, fail
	# 114: every flag set, then an operation of each F and D kind: the flags stay, none cleared by an instruction
	li	s4, 114
	li	t0, 0xffffffff3f800000
	fmv.d.x	ft4, t0
	li	t0, 0xffffffff40400000
	fmv.d.x	ft5, t0
	li	t0, 0x4008000000000000
	fmv.d.x	ft1, t0
	li	t6, 3
	li	t0, 31
	fsflags	t0
	fadd.s	ft3, ft4, ft5, rne
	fsub.s	ft3, ft4, ft5, rne
	fmul.s	ft3, ft4, ft5, rne
	fdiv.s	ft3, ft4, ft5, rne
	fsqrt.s	ft3, ft4, rne
	fmadd.s	ft3, ft4, ft5, ft4, rne
	fmsub.s	ft3, ft4, ft5, ft4, rne
	fnmsub.s	ft3, ft4, ft5, ft4, rne
	fnmadd.s	ft3, ft4, ft5, ft4, rne
	fmin.s	ft3, ft4, ft5
	fmax.s	ft3, ft4, ft5
	feq.s	t4, ft4, ft5
	flt.s	t4, ft4, ft5
	fle.s	t4, ft4, ft5
	fcvt.w.s	t4, ft4, rtz
	fcvt.w.s	t4, ft4, rne
	fcvt.wu.s	t4, ft4, rtz
	fcvt.wu.s	t4, ft4, rne
	fcvt.l.s	t4, ft4, rtz
	fcvt.l.s	t4, ft4, rne
	fcvt.lu.s	t4, ft4, rtz
	fcvt.lu.s	t4, ft4, rne
	fcvt.s.w	ft3, t6, rne
	fcvt.s.wu	ft3, t6, rne
	fcvt.s.l	ft3, t6, rne
	fcvt.s.lu	ft3, t6, rne
	fadd.d	ft3, ft0, ft1, rne
	fsub.d	ft3, ft0, ft1, rne
	fmul.d	ft3, ft0, ft1, rne
	fdiv.d	ft3, ft0, ft1, rne
	fsqrt.d	ft3, ft0, rne
	fmadd.d	ft3, ft0, ft1, ft0, rne
	fmsub.d	ft3, ft0, ft1, ft0, rne
	fnmsub.d	ft3, ft0, ft1, ft0, rne
	fnmadd.d	ft3, ft0, ft1, ft0, rne
	fmin.d	ft3, ft0, ft1
	fmax.d	ft3, ft0, ft1
	feq.d	t4, ft0, ft1
	flt.d	t4, ft0, ft1
	fle.d	t4, ft0, ft1
	fcvt.w.d	t4, ft0, rtz
	fcvt.w.d	t4, ft0, rne
	fcvt.wu.d	t4, ft0, rtz
	fcvt.wu.d	t4, ft0, rne
	fcvt.l.d	t4, ft0, rtz
	fcvt.l.d	t4, ft0, rne
	fcvt.lu.d	t4, ft0, rtz
	fcvt.lu.d	t4, ft0, rne
	fcvt.d.w	ft3, t6, rne
	fcvt.d.wu	ft3, t6, rne
	fcvt.d.l	ft3, t6, rne
	fcvt.d.lu	ft3, t6, rne
	fcvt.s.d	ft3, ft0, rne
	fcvt.d.s	ft3, ft4, rne
	frflags	t3
	li	t5, 31
	bne	t3, t5, fail
	fsflags	zero
	# 115: fcvt.w.s of 2^31 less an ulp, rtz
	li	s4, 115
	li	t0, 0xffffffff4effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffff80
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 116: fcvt.w.s of 2^31 less an ulp, rne
	li	s4, 116
	li	t0, 0xffffffff4effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffff80
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 117: fcvt.w.s of 2^32 less an ulp, rtz
	li	s4, 117
	li	t0, 0xffffffff4f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 118: fcvt.w.s of 2^32 less an ulp, rne
	li	s4, 118
	li	t0, 0xffffffff4f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 119: fcvt.w.s of 2^63 less an ulp, rtz
	li	s4, 119
	li	t0, 0xffffffff5effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 120: fcvt.w.s of 2^63 less an ulp, rne
	li	s4, 120
	li	t0, 0xffffffff5effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 121: fcvt.w.s of 2^64 less an ulp, rtz
	li	s4, 121
	li	t0, 0xffffffff5f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 122: fcvt.w.s of 2^64 less an ulp, rne
	li	s4, 122
	li	t0, 0xffffffff5f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 123: fcvt.wu.s of 2^31 less an ulp, rtz
	li	s4, 123
	li	t0, 0xffffffff4effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffff80
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 124: fcvt.wu.s of 2^31 less an ulp, rne
	li	s4, 124
	li	t0, 0xffffffff4effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffff80
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 125: fcvt.wu.s of 2^32 less an ulp, rtz
	li	s4, 125
	li	t0, 0xffffffff4f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffff00
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 126: fcvt.wu.s of 2^32 less an ulp, rne
	li	s4, 126
	li	t0, 0xffffffff4f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffff00
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 127: fcvt.wu.s of 2^63 less an ulp, rtz
	li	s4, 127
	li	t0, 0xffffffff5effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 128: fcvt.wu.s of 2^63 less an ulp, rne
	li	s4, 128
	li	t0, 0xffffffff5effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 129: fcvt.wu.s of 2^64 less an ulp, rtz
	li	s4, 129
	li	t0, 0xffffffff5f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 130: fcvt.wu.s of 2^64 less an ulp, rne
	li	s4, 130
	li	t0, 0xffffffff5f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 131: fcvt.l.s of 2^31 less an ulp, rtz
	li	s4, 131
	li	t0, 0xffffffff4effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffff80
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 132: fcvt.l.s of 2^31 less an ulp, rne
	li	s4, 132
	li	t0, 0xffffffff4effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffff80
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 133: fcvt.l.s of 2^32 less an ulp, rtz
	li	s4, 133
	li	t0, 0xffffffff4f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffff00
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 134: fcvt.l.s of 2^32 less an ulp, rne
	li	s4, 134
	li	t0, 0xffffffff4f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffff00
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 135: fcvt.l.s of 2^63 less an ulp, rtz
	li	s4, 135
	li	t0, 0xffffffff5effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffff8000000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 136: fcvt.l.s of 2^63 less an ulp, rne
	li	s4, 136
	li	t0, 0xffffffff5effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffff8000000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 137: fcvt.l.s of 2^64 less an ulp, rtz
	li	s4, 137
	li	t0, 0xffffffff5f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 138: fcvt.l.s of 2^64 less an ulp, rne
	li	s4, 138
	li	t0, 0xffffffff5f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 139: fcvt.lu.s of 2^31 less an ulp, rtz
	li	s4, 139
	li	t0, 0xffffffff4effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffff80
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 140: fcvt.lu.s of 2^31 less an ulp, rne
	li	s4, 140
	li	t0, 0xffffffff4effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffff80
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 141: fcvt.lu.s of 2^32 less an ulp, rtz
	li	s4, 141
	li	t0, 0xffffffff4f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffff00
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 142: fcvt.lu.s of 2^32 less an ulp, rne
	li	s4, 142
	li	t0, 0xffffffff4f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffff00
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 143: fcvt.lu.s of 2^63 less an ulp, rtz
	li	s4, 143
	li	t0, 0xffffffff5effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffff8000000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 144: fcvt.lu.s of 2^63 less an ulp, rne
	li	s4, 144
	li	t0, 0xffffffff5effffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffff8000000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 145: fcvt.lu.s of 2^64 less an ulp, rtz
	li	s4, 145
	li	t0, 0xffffffff5f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffff0000000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 146: fcvt.lu.s of 2^64 less an ulp, rne
	li	s4, 146
	li	t0, 0xffffffff5f7fffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.s	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffff0000000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 147: fcvt.w.d of 2^31 less an ulp, rtz
	li	s4, 147
	li	t0, 0x41dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 1
	bne	t3, t5, fail
	# 148: fcvt.w.d of 2^31 less an ulp, rne
	li	s4, 148
	li	t0, 0x41dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 149: fcvt.w.d of 2^32 less an ulp, rtz
	li	s4, 149
	li	t0, 0x41efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 150: fcvt.w.d of 2^32 less an ulp, rne
	li	s4, 150
	li	t0, 0x41efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 151: fcvt.w.d of 2^63 less an ulp, rtz
	li	s4, 151
	li	t0, 0x43dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 152: fcvt.w.d of 2^63 less an ulp, rne
	li	s4, 152
	li	t0, 0x43dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 153: fcvt.w.d of 2^64 less an ulp, rtz
	li	s4, 153
	li	t0, 0x43efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 154: fcvt.w.d of 2^64 less an ulp, rne
	li	s4, 154
	li	t0, 0x43efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 155: fcvt.wu.d of 2^31 less an ulp, rtz
	li	s4, 155
	li	t0, 0x41dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 1
	bne	t3, t5, fail
	# 156: fcvt.wu.d of 2^31 less an ulp, rne
	li	s4, 156
	li	t0, 0x41dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffff80000000
	bne	t4, t5, fail
	li	t5, 1
	bne	t3, t5, fail
	# 157: fcvt.wu.d of 2^32 less an ulp, rtz
	li	s4, 157
	li	t0, 0x41efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 1
	bne	t3, t5, fail
	# 158: fcvt.wu.d of 2^32 less an ulp, rne
	li	s4, 158
	li	t0, 0x41efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 159: fcvt.wu.d of 2^63 less an ulp, rtz
	li	s4, 159
	li	t0, 0x43dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 160: fcvt.wu.d of 2^63 less an ulp, rne
	li	s4, 160
	li	t0, 0x43dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 161: fcvt.wu.d of 2^64 less an ulp, rtz
	li	s4, 161
	li	t0, 0x43efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 162: fcvt.wu.d of 2^64 less an ulp, rne
	li	s4, 162
	li	t0, 0x43efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.wu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 163: fcvt.l.d of 2^31 less an ulp, rtz
	li	s4, 163
	li	t0, 0x41dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 1
	bne	t3, t5, fail
	# 164: fcvt.l.d of 2^31 less an ulp, rne
	li	s4, 164
	li	t0, 0x41dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x80000000
	bne	t4, t5, fail
	li	t5, 1
	bne	t3, t5, fail
	# 165: fcvt.l.d of 2^32 less an ulp, rtz
	li	s4, 165
	li	t0, 0x41efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffff
	bne	t4, t5, fail
	li	t5, 1
	bne	t3, t5, fail
	# 166: fcvt.l.d of 2^32 less an ulp, rne
	li	s4, 166
	li	t0, 0x41efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x100000000
	bne	t4, t5, fail
	li	t5, 1
	bne	t3, t5, fail
	# 167: fcvt.l.d of 2^63 less an ulp, rtz
	li	s4, 167
	li	t0, 0x43dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7ffffffffffffc00
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 168: fcvt.l.d of 2^63 less an ulp, rne
	li	s4, 168
	li	t0, 0x43dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x7ffffffffffffc00
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 169: fcvt.l.d of 2^64 less an ulp, rtz
	li	s4, 169
	li	t0, 0x43efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 170: fcvt.l.d of 2^64 less an ulp, rne
	li	s4, 170
	li	t0, 0x43efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.l.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x7fffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 171: fcvt.lu.d of 2^31 less an ulp, rtz
	li	s4, 171
	li	t0, 0x41dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 1
	bne	t3, t5, fail
	# 172: fcvt.lu.d of 2^31 less an ulp, rne
	li	s4, 172
	li	t0, 0x41dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x80000000
	bne	t4, t5, fail
	li	t5, 1
	bne	t3, t5, fail
	# 173: fcvt.lu.d of 2^32 less an ulp, rtz
	li	s4, 173
	li	t0, 0x41efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffff
	bne	t4, t5, fail
	li	t5, 1
	bne	t3, t5, fail
	# 174: fcvt.lu.d of 2^32 less an ulp, rne
	li	s4, 174
	li	t0, 0x41efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x100000000
	bne	t4, t5, fail
	li	t5, 1
	bne	t3, t5, fail
	# 175: fcvt.lu.d of 2^63 less an ulp, rtz
	li	s4, 175
	li	t0, 0x43dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7ffffffffffffc00
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 176: fcvt.lu.d of 2^63 less an ulp, rne
	li	s4, 176
	li	t0, 0x43dfffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0x7ffffffffffffc00
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 177: fcvt.lu.d of 2^64 less an ulp, rtz
	li	s4, 177
	li	t0, 0x43efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0xfffffffffffff800
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 178: fcvt.lu.d of 2^64 less an ulp, rne
	li	s4, 178
	li	t0, 0x43efffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rne
	frflags	t3
	li	t5, 0xfffffffffffff800
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 179: fclass.s of -sNaN, a full payload
	li	s4, 179
	li	t0, 0xffffffffffbfffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.s	t4, ft0
	frflags	t3
	li	t5, 0x100
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 180: fclass.d of -sNaN, a full payload
	li	s4, 180
	li	t0, 0xfff7ffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fclass.d	t4, ft0
	frflags	t3
	li	t5, 0x100
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 181: fcvt.s.d of -sNaN, a full payload: the canonical NaN, NV
	li	s4, 181
	li	t0, 0xfff7ffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.s.d	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff7fc00000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 182: fcvt.s.d of -qNaN, a full payload: the canonical NaN
	li	s4, 182
	li	t0, 0xffffffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.s.d	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0xffffffff7fc00000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 183: fcvt.d.s of -sNaN, a full payload: the canonical NaN, NV
	li	s4, 183
	li	t0, 0xffffffffffbfffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.d.s	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x7ff8000000000000
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 184: fcvt.d.s of -qNaN, a full payload: the canonical NaN
	li	s4, 184
	li	t0, 0xffffffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.d.s	ft3, ft0, rne
	frflags	t3
	fmv.x.d	t4, ft3
	li	t5, 0x7ff8000000000000
	bne	t4, t5, fail
	li	t5, 0
	bne	t3, t5, fail
	# 185: fcvt.w.s of -sNaN, a full payload: the greatest, NV
	li	s4, 185
	li	t0, 0xffffffffffbfffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.w.s	t4, ft0, rtz
	frflags	t3
	li	t5, 0x7fffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	# 186: fcvt.lu.d of -sNaN, a full payload: the greatest, NV
	li	s4, 186
	li	t0, 0xfff7ffffffffffff
	fmv.d.x	ft0, t0
	fsflags	zero
	fcvt.lu.d	t4, ft0, rtz
	frflags	t3
	li	t5, 0xffffffffffffffff
	bne	t4, t5, fail
	li	t5, 16
	bne	t3, t5, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:
	mv	a0, s4
	li	a7, 93
	ecall

	.data
	.p2align	3
buf:
	.dword	0, 0
