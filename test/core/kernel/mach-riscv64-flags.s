# CRS23 A5: the exceptions floats raise, kept across calls, a jump to another function and one through a register, and read and written as a C library
# does; then every operation's in the default mode (doc/core/SPEC.md §44.6)
# with: mach-riscv64-sweep.s
# exit: 0
# stdout: "c67c445ba5bcc6e9\n763d8fe0c27cd184\n347ef217b7214eaf\n1a8a4923f89eadb3\n"
	.text
	.globl	_start
_start:	li	s4, 1
	call	getsticky		# none at first
	bnez	a0, fail
	li	s4, 2			# raised below two calls, read here
	call	thirds
	call	getsticky
	li	t0, 1
	bne	a0, t0, fail
	li	s4, 3			# one more through a register, by a jump from there
	la	t0, over
	jalr	t0
	call	getsticky
	li	t0, 9
	bne	a0, t0, fail
	li	s4, 4			# what was there comes back, and what is given stands
	li	a0, 0x12
	call	setsticky
	li	t0, 9
	bne	a0, t0, fail
	call	getsticky
	li	t0, 0x12
	bne	a0, t0, fail
	li	s4, 5			# an exact sum leaves them
	fadd.d	ft0, fs0, fs0
	frflags	a0
	bne	a0, t0, fail
	li	s4, 6			# a bit set and a bit cleared by itself
	csrsi	fflags, 1
	csrci	fflags, 2
	frcsr	a0
	li	t0, 0x11
	bne	a0, t0, fail
	li	s4, 7			# in a loop: the quotient by 3 is inexact, the fourth's by 0 raises divide-by-zero alone, and inexact still stands from the first
	fsflags	zero
	li	s1, 4
	li	s2, 0
1:	addi	s1, s1, -1
	fcvt.d.w	fa1, s1
	fdiv.d	fa0, fs0, fa1
	frflags	t0
	slli	s2, s2, 5
	or	s2, s2, t0
	bnez	s1, 1b
	li	t0, 0x08429		# 1/3, 1/2, 1/1, 1/0
	bne	s2, t0, fail
	li	s4, 8			# infinity by zero is invalid though a quiet NaN is added
	li	t0, 0x7ff0000000000000
	fmv.d.x	fa0, t0
	fmv.d.x	fa1, zero
	li	t0, 0x7ff8000000000000
	fmv.d.x	fa2, t0
	fsflags	zero
	fmadd.d	fa3, fa0, fa1, fa2
	fsflags	a0, zero
	li	t0, 16
	bne	a0, t0, fail
	li	t1, 0x7f800000
	fmv.w.x	fa0, t1
	fmv.w.x	fa1, zero
	li	t1, 0x7fc00000
	fmv.w.x	fa2, t1
	fnmsub.s	fa3, fa1, fa0, fa2
	fsflags	a0, zero
	bne	a0, t0, fail
	call	sweep
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s4
	li	a7, 93
	ecall
getsticky:
	frflags	a0
	ret
setsticky:
	mv	a5, a0
	frflags	a0
	fsflags	a5
	ret
thirds:	addi	sp, sp, -16
	sd	ra, 8(sp)
	call	third
	ld	ra, 8(sp)
	addi	sp, sp, 16
	ret
third:	li	t0, 1
	fcvt.d.w	fs0, t0
	li	t0, 3
	fcvt.d.w	ft1, t0
	fdiv.d	fa0, fs0, ft1
	ret
over:	j	zeroth
zeroth:	fmv.d.x	ft1, zero
	fdiv.d	fa0, fs0, ft1
	ret
