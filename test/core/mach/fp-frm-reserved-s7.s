# A reserved frm read in DYN (CRS23 A8b; rv-crs23-a8-2, LOW 5; doc/core/SPEC.md §45.3): fcvt.d.s is exact in every mode, so the table's
# row for FCVT_D_S (exact-rm) refuses only a reserved mode, and DYN's frm of 5 to 7 is one: the ISA manual's F chapter makes the
# instruction illegal. frm itself holds any three bits: fsrmi writes 7 and frrm reads it back. 1: frm RMM (4), the last mode; 2: fcvt.d.s
# in DYN with frm RMM, exact; 3: fsrmi writes the reserved 7, the old 4 returned; 4: fcvt.d.s in DYN with frm 7, an illegal instruction
# (on Linux SIGILL): the table refuses it by name at step 4, as fpsample's refused-programs states. One record a program: the trap
# ends it. A table that runs past the trap exits 4 (the step), else the failing step's number
# Modes 6 and 7 are reserved too (the A8b review's LOW): fp-frm-reserved-wu6.s writes 6, fp-frm-reserved-s7.s 7, each refused at step 4
	.option	arch, +m, +a, +f, +d, +c
	.text
	.globl	_start
_start:
	# 1: frm RMM
	li	s4, 1
	fsrmi	4
	frrm	t1
	li	t2, 4
	bne	t1, t2, fail
	# 2: fcvt.d.s in DYN with frm RMM: exact
	li	s4, 2
	li	t0, 0xffffffff3fc00000
	fmv.d.x	ft1, t0
	fcvt.d.s	ft0, ft1, dyn
	fmv.x.d	t1, ft0
	li	t2, 0x3ff8000000000000
	bne	t1, t2, fail
	# 3: the reserved frm 7 written and read back
	li	s4, 3
	fsrmi	t3, 7
	li	t2, 4
	bne	t3, t2, fail
	frrm	t1
	li	t2, 7
	bne	t1, t2, fail
	# 4: fcvt.d.s in DYN with frm 7: an illegal instruction
	li	s4, 4
	fcvt.d.s	ft0, ft1, dyn
fail:
	mv	a0, s4
	li	a7, 93
	ecall
