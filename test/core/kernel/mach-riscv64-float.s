# CRS23 A5's judge of the float instructions on the flat dialect (doc/core/SPEC.md §44.7): each operation over a table of operands, its
# result written to stdout, 8 bytes each; no flag is read and no rounding mode set. rv64i's output is mach-riscv64-float.txt.
	.macro	OUT r
	fsd	\r, 0(s2)
	addi	s2, s2, 8
	.endm
	.macro	OUTX r
	sd	\r, 0(s2)
	addi	s2, s2, 8
	.endm
	.text
	.globl	_start
_start:
	la	s0, pairs
	la	s2, out
	li	s3, 14
1:	fld	fa0, 0(s0)
	fld	fa1, 8(s0)
	fadd.d	fa2, fa0, fa1
	OUT	fa2
	fsub.d	fa2, fa0, fa1
	OUT	fa2
	fmul.d	fa2, fa0, fa1
	OUT	fa2
	fdiv.d	fa2, fa0, fa1
	OUT	fa2
	fsqrt.d	fa2, fa0
	OUT	fa2
	fmin.d	fa2, fa0, fa1
	OUT	fa2
	fmax.d	fa2, fa0, fa1
	OUT	fa2
	feq.d	a0, fa0, fa1
	OUTX	a0
	flt.d	a0, fa0, fa1
	OUTX	a0
	fle.d	a0, fa0, fa1
	OUTX	a0
	fclass.d a0, fa0
	OUTX	a0
	fcvt.w.d a0, fa0, rtz
	OUTX	a0
	fcvt.wu.d a0, fa0, rtz
	OUTX	a0
	fcvt.l.d a0, fa0, rtz
	OUTX	a0
	fcvt.lu.d a0, fa0, rtz
	OUTX	a0
	fcvt.w.d a0, fa0, rne
	OUTX	a0
	fcvt.lu.d a0, fa0, rne
	OUTX	a0
	fcvt.s.d fa3, fa0
	OUT	fa3
	fcvt.s.d fa4, fa1
	fadd.s	fa2, fa3, fa4
	OUT	fa2
	fsub.s	fa2, fa3, fa4
	OUT	fa2
	fmul.s	fa2, fa3, fa4
	OUT	fa2
	fdiv.s	fa2, fa3, fa4
	OUT	fa2
	fsqrt.s	fa2, fa3
	OUT	fa2
	fmin.s	fa2, fa3, fa4
	OUT	fa2
	flt.s	a0, fa3, fa4
	OUTX	a0
	fcvt.w.s a0, fa3, rtz
	OUTX	a0
	fcvt.lu.s a0, fa3, rne
	OUTX	a0
	fcvt.d.s fa2, fa3
	OUT	fa2
	addi	s0, s0, 16
	addi	s3, s3, -1
	bnez	s3, 1b
	# integers as floats, and a single that is not boxed
	la	s0, ints
	li	s3, 6
2:	ld	a1, 0(s0)
	fcvt.d.w fa2, a1
	OUT	fa2
	fcvt.d.wu fa2, a1
	OUT	fa2
	fcvt.d.l fa2, a1
	OUT	fa2
	fcvt.d.lu fa2, a1
	OUT	fa2
	fcvt.s.w fa2, a1
	OUT	fa2
	fcvt.s.l fa2, a1
	OUT	fa2
	fcvt.s.lu fa2, a1
	OUT	fa2
	fmv.d.x	fa3, a1
	fadd.s	fa2, fa3, fa3
	OUT	fa2
	addi	s0, s0, 8
	addi	s3, s3, -1
	bnez	s3, 2b
	li	a0, 1
	la	a1, out
	sub	a2, s2, a1
	li	a7, 64
	ecall
	li	a0, 0
	li	a7, 94
	ecall

	.data
	.p2align 3
pairs:	.double	1.5, 2.25
	.double	-0.0, 0.0
	.double	0.1, -3.7
	.double	2.5, 0.0
	.double	-3.5, 1e300
	.double	1e-310, 3.0
	.double	2147483647.5, 0.333
	.double	-2147483648.5, -1.0
	.double	4294967295.5, 16777217.0
	.double	9223372036854775808.0, 2.0
	.double	-0.75, 1e-45
	.quad	0x7ff0000000000000, 0xfff0000000000000
	.quad	0x7ff8000000000123, 0x3ff0000000000000
	.quad	0xfff0000000000001, 0x7ff8000000000000
ints:	.quad	1, -1, 0x7fffffffffffffff, 0x8000000080000001, 0xffffffff3f800000, 0x1000001
	.bss
	.p2align 3
out:	.zero	8192
