# test/asm/rv64i/fp-csr.s (rv64i's program) with no instruction in a rounding mode other than the default (CRS23 A6, SPEC §45.3):
# its steps 5 and 6 rounded RUP and in DYN with frm RUP, which RISC-V's meaning table refuses by name; here 5 is DYN with frm RNE
# and 6 a static RNE with frm RDN, and 11's fadd.d (DYN, frm RTZ) is RNE. The rest as written: fflags accrued, frm, fcsr's view of
# both, the swaps, the immediate forms, csrs and csrc, feq quiet and flt signalling. The exit status 0, or the failing step's number
# exit: 0
	.text
	.globl	_start
_start:
	# 1: fcsr cleared reads 0
	li	s4, 1
	fscsr	zero
	frcsr	t0
	bnez	t0, fail
	# 2: 1/0 raises DZ, then 1/3 NX: accrued, DZ|NX
	li	s4, 2
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft0, t0
	fmv.d.x	ft1, zero
	fdiv.d	ft2, ft0, ft1
	li	t0, 0x4008000000000000
	fmv.d.x	ft1, t0
	fdiv.d	ft2, ft0, ft1
	frflags	t1
	li	t2, 9
	bne	t1, t2, fail
	# 3: fsflags swaps: the old flags returned, the new written
	li	s4, 3
	li	t0, 0x10
	fsflags	t3, t0
	bne	t3, t2, fail
	frflags	t1
	bne	t1, t0, fail
	# 4: fsrmi swaps frm; fcsr reads frm in bits 7:5 beside fflags
	li	s4, 4
	fsrmi	t3, 3
	bnez	t3, fail
	frcsr	t1
	li	t2, 0x70
	bne	t1, t2, fail
	# 5: DYN with frm RNE rounds to nearest (fp-csr's 5 has it RUP, which the table refuses by name)
	li	s4, 5
	fsrmi	0
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft0, t0
	fdiv.d	ft2, ft0, ft1, dyn
	fmv.x.d	t1, ft2
	li	t2, 0x3fd5555555555555
	bne	t1, t2, fail
	# 6: a static rm ignores frm (RDN): to nearest
	li	s4, 6
	fsrmi	2
	fdiv.d	ft2, ft0, ft1, rne
	fmv.x.d	t1, ft2
	li	t2, 0x3fd5555555555555
	bne	t1, t2, fail
	frrm	t1
	li	t2, 2
	bne	t1, t2, fail
	# 7: fscsr writes both fields and returns the old fcsr
	li	s4, 7
	li	t0, 0x83
	fscsr	t3, t0
	frrm	t1
	li	t2, 4
	bne	t1, t2, fail
	frflags	t1
	li	t2, 3
	bne	t1, t2, fail
	li	t2, 0x51
	bne	t3, t2, fail
	# 8: csrs and csrc on fflags set and clear bits
	li	s4, 8
	fsflagsi	0
	csrsi	fflags, 5
	frflags	t1
	li	t2, 5
	bne	t1, t2, fail
	csrci	fflags, 1
	frflags	t1
	li	t2, 4
	bne	t1, t2, fail
	# 9: writing fflags leaves frm, writing frm leaves fflags
	li	s4, 9
	frrm	t1
	li	t2, 4
	bne	t1, t2, fail
	fsrmi	1
	frflags	t1
	li	t2, 4
	bne	t1, t2, fail
	frrm	t1
	li	t2, 1
	bne	t1, t2, fail
	# 10: feq of a quiet NaN raises nothing; flt and fle of it raise NV
	li	s4, 10
	fsflags	zero
	li	t0, 0x7ff8000000000000
	fmv.d.x	ft0, t0
	feq.d	t1, ft0, ft0
	bnez	t1, fail
	frflags	t1
	bnez	t1, fail
	flt.d	t1, ft0, ft0
	bnez	t1, fail
	frflags	t1
	li	t2, 16
	bne	t1, t2, fail
	fsflags	zero
	fle.d	t1, ft0, ft0
	frflags	t1
	bne	t1, t2, fail
	# 11: an exact operation leaves the accrued flags as they are (3 + 3)
	li	s4, 11
	fadd.d	ft2, ft1, ft1, rne
	frflags	t1
	bne	t1, t2, fail
	fmv.x.d	t1, ft2
	li	t2, 0x4018000000000000
	bne	t1, t2, fail
	# 12: fcsr's reserved bits read as zero after a write of all ones
	li	s4, 12
	li	t0, -1
	fscsr	t0
	frcsr	t1
	li	t2, 0xff
	bne	t1, t2, fail
	fscsr	zero
	li	a0, 0
	li	a7, 93
	ecall
fail:
	mv	a0, s4
	li	a7, 93
	ecall
