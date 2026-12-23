# CRS23 A5: every F and D operation that rounds or raises, in the mode frm holds, over the corners of each format and operands by chance; a line of
# hexadecimal for each part, its results and the exceptions each raised mixed into one number (doc/core/SPEC.md §44.6). `sweep` is called by
# mach-riscv64-flags.s and mach-riscv64-modes.s
	.text
	.globl	sweep
# the result X (a register of floats, or a0) and what fflags holds, which is cleared, into s0
.macro	noted	x
	.ifnc	\x,a0
	fmv.x.d	a0, \x
	.endif
	call	note
.endm
.macro	two	op:vararg
	.irp	o, \op
	\o	fa3, fa0, fa1
	noted	fa3
	.endr
.endm
.macro	whether	op:vararg
	.irp	o, \op
	\o	a0, fa0, fa1
	noted	a0
	.endr
.endm
.macro	three	op:vararg
	.irp	o, \op
	\o	fa3, fa0, fa1, fa2
	noted	fa3
	.endr
.endm
note:	fsflags	t1, zero
	slli	t1, t1, 1
	xor	s0, s0, a0
	li	t6, 0x9e3779b97f4a7c15
	mul	s0, s0, t6
	add	s0, s0, t1
	srli	t6, s0, 29
	xor	s0, s0, t6
	ret

pairs_d:
	addi	sp, sp, -16
	sd	ra, 8(sp)
	two	fadd.d, fsub.d, fmul.d, fdiv.d, fmin.d, fmax.d
	whether	feq.d, flt.d, fle.d
	j	back
pairs_s:
	addi	sp, sp, -16
	sd	ra, 8(sp)
	two	fadd.s, fsub.s, fmul.s, fdiv.s, fmin.s, fmax.s
	whether	feq.s, flt.s, fle.s
	j	back
threes_d:
	addi	sp, sp, -16
	sd	ra, 8(sp)
	three	fmadd.d, fmsub.d, fnmsub.d, fnmadd.d
	j	back
threes_s:
	addi	sp, sp, -16
	sd	ra, 8(sp)
	three	fmadd.s, fmsub.s, fnmsub.s, fnmadd.s
	j	back
# fa0's and s7's bits by every conversion, and the roots
ones:	addi	sp, sp, -16
	sd	ra, 8(sp)
	fsqrt.d	fa3, fa0
	noted	fa3
	fcvt.s.d	fa3, fa0
	noted	fa3
	.irp	o, w, wu, l, lu
	fcvt.\o\().d	a0, fa0
	noted	a0
	fcvt.\o\().d	a0, fa0, rtz
	noted	a0
	fcvt.s.\o	fa3, s7
	noted	fa3
	fcvt.d.\o	fa3, s7
	noted	fa3
	.endr
	fmv.w.x	fa1, s7
	fsqrt.s	fa3, fa1
	noted	fa3
	fcvt.d.s	fa3, fa1
	noted	fa3
	.irp	o, w, wu, l, lu
	fcvt.\o\().s	a0, fa1
	noted	a0
	.endr
back:	ld	ra, 8(sp)
	addi	sp, sp, 16
	ret

sweep:	addi	sp, sp, -16
	sd	ra, 8(sp)
	li	s0, 0
	fsflags	zero
	li	s1, 88172645463325252
	# every two, and with them every one of a few to add
	la	s2, doubles
	li	s3, 0
1:	li	s4, 0
2:	slli	t0, s3, 3
	add	t0, t0, s2
	fld	fa0, 0(t0)
	slli	t0, s4, 3
	add	t0, t0, s2
	fld	fa1, 0(t0)
	call	pairs_d
	la	s5, few
3:	fld	fa2, 0(s5)
	call	threes_d
	addi	s5, s5, 8
	la	t0, few_end
	bne	s5, t0, 3b
	addi	s4, s4, 1
	li	t0, 22
	bne	s4, t0, 2b
	addi	s3, s3, 1
	bne	s3, t0, 1b
	call	hex
	la	s2, singles
	li	s3, 0
1:	li	s4, 0
2:	slli	t0, s3, 2
	add	t0, t0, s2
	flw	fa0, 0(t0)
	slli	t0, s4, 2
	add	t0, t0, s2
	flw	fa1, 0(t0)
	call	pairs_s
	la	s5, few_s
3:	flw	fa2, 0(s5)
	call	threes_s
	addi	s5, s5, 4
	la	t0, few_s_end
	bne	s5, t0, 3b
	addi	s4, s4, 1
	li	t0, 22
	bne	s4, t0, 2b
	addi	s3, s3, 1
	bne	s3, t0, 1b
	call	hex
	# every one
	la	s2, doubles
1:	ld	s7, 0(s2)
	fmv.d.x	fa0, s7
	call	ones
	addi	s2, s2, 8
	la	t0, singles_end
	bne	s2, t0, 1b
	call	hex
	# by chance: exponents near one another, and products that are too small, and too great
	la	s2, near
1:	li	s3, 150
2:	call	chance
	and	a0, a0, s6
	ld	t0, 0(s2)
	add	a0, a0, t0
	fmv.d.x	fa0, a0
	mv	s7, a0
	call	ones
	call	chance
	and	a0, a0, s6
	ld	t0, 8(s2)
	add	a0, a0, t0
	fmv.d.x	fa1, a0
	call	chance
	and	a0, a0, s6
	ld	t0, 16(s2)
	add	a0, a0, t0
	fmv.d.x	fa2, a0
	call	pairs_d
	call	threes_d
	call	chance
	li	t1, 0x9fffffff
	and	a0, a0, t1
	lw	t0, 24(s2)
	add	a0, a0, t0
	fmv.w.x	fa0, a0
	call	chance
	li	t1, 0x9fffffff
	and	a0, a0, t1
	lw	t0, 28(s2)
	add	a0, a0, t0
	fmv.w.x	fa1, a0
	call	chance
	li	t1, 0x9fffffff
	and	a0, a0, t1
	lw	t0, 32(s2)
	add	a0, a0, t0
	fmv.w.x	fa2, a0
	call	pairs_s
	call	threes_s
	addi	s3, s3, -1
	bnez	s3, 2b
	addi	s2, s2, 40
	la	t0, near_end
	bne	s2, t0, 1b
	call	hex
	j	back
# a0 the next number by chance; s6 what is kept of one: the sign, 7 bits of the exponent, the fraction
chance:	slli	t0, s1, 13
	xor	s1, s1, t0
	srli	t0, s1, 7
	xor	s1, s1, t0
	slli	t0, s1, 17
	xor	s1, s1, t0
	mv	a0, s1
	li	s6, 0x87ffffffffffffff
	ret
# s0 in hexadecimal, a line
hex:	la	a1, line+16
	li	t0, 16
	mv	t1, s0
1:	andi	t2, t1, 15
	la	t3, digits
	add	t3, t3, t2
	lbu	t2, 0(t3)
	addi	a1, a1, -1
	sb	t2, 0(a1)
	srli	t1, t1, 4
	addi	t0, t0, -1
	bnez	t0, 1b
	li	a0, 1
	li	a2, 17
	li	a7, 64
	ecall
	li	s0, 0
	ret
	.section .rodata
	.balign 8
digits:	.ascii	"0123456789abcdef"
doubles:
	.quad	0, 0x8000000000000000, 1, 0x800fffffffffffff, 0x0010000000000000, 0x8010000000000001, 0x3ff0000000000000, 0xbff0000000000001
	.quad	0x3fefffffffffffff, 0x3ca0000000000000, 0xbca8000000000000, 0x4340000000000001, 0x7fefffffffffffff, 0xffe0000000000000, 0x7ff0000000000000, 0xfff0000000000000
	.quad	0x7ff8000000000000, 0xfff0000000000001, 0x3fe0000000000001, 0x4008000000000000, 0x20000000000fffff, 0x9fefffffffffffff
	# for one alone: halves, the ends of the integers, and of the singles
	.quad	0x3fe0000000000000, 0xbfe0000000000000, 0x3ff8000000000000, 0xc004000000000000, 0x3fdfffffffffffff, 0x4330000000000001, 0xc32fffffffffffff
	.quad	0x41dfffffffe00000, 0xc1e0000000100000, 0x41e0000000000000, 0x41efffffffe00000, 0x41effffffff00000, 0x43dfffffffffffff, 0x43e0000000000000, 0xc3e0000000000000, 0xc3e0000000000001, 0x43efffffffffffff, 0x43f0000000000000
	.quad	0x47efffffe0000000, 0x47effffff0000000, 0x47efffffefffffff, 0xc7f0000000000000, 0x380fffffe0000000, 0x380ffffff0000000, 0xb80fffffefffffff, 0x3690000000000000, 0x3690000000000001, 0xb6a8000000000000, 0x3810000010000000
	.quad	0x7fffffffffffffff, 0x0020000000000001, 0x8000000080000001, 0x0000000001000001, 0xfffffffffeffffff
singles:
	.word	0, 0x80000000, 1, 0x807fffff, 0x00800000, 0x80800001, 0x3f800000, 0xbf800001, 0x3f7fffff, 0x33800000, 0xb3c00000
	.word	0x4b800001, 0x7f7fffff, 0xff000000, 0x7f800000, 0xff800000, 0x7fc00000, 0xff800001, 0x3f000001, 0x40400000, 0x2000007f, 0x9fffffff
singles_end:
few:	.quad	0, 0x8000000000000000, 0x8000000000000001, 0x3cb0000000000000, 0xbff0000000000000, 0x7fefffffffffffff, 0xfff0000000000000, 0x7ff0000000000001
few_end:
few_s:	.word	0, 0x80000000, 0x80000001, 0x34000000, 0xbf800000, 0x7f7fffff, 0xff800000, 0x7f800001
few_s_end:
	# the least exponents of three operands, a double's and a single's
near:	.quad	0x3c00000000000000, 0x3c00000000000000, 0x3c00000000000000
	.word	0x30000000, 0x30000000, 0x30000000, 0
	.quad	0x0000000000000000, 0x3c00000000000000, 0x0000000000000000
	.word	0x00000000, 0x28000000, 0x00000000, 0
	.quad	0x7800000000000000, 0x3c00000000000000, 0x7800000000000000
	.word	0x60000000, 0x30000000, 0x60000000, 0
near_end:
	.data
line:	.ascii	"................\n"
