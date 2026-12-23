# CRS23 A5: every F and D operation in each rounding mode by frm, which a called function reads, then some in the instructions' own modes, a
# conversion that has one besides, and frm and fflags as fcsr gives them (doc/core/SPEC.md §44.6, §45.2)
# with: mach-riscv64-sweep.s
# exit: 0
# stdout: "c67c445ba5bcc6e9\n763d8fe0c27cd184\n347ef217b7214eaf\n1a8a4923f89eadb3\n179a43b39684ebfc\n9a81798ea305ac2c\n11d3c6cd391ee0d3\n50f71a51520715e5\nab52a89e1d354b54\n812c6a93da66dbff\n4f4070f4f7e01c26\n58c6649d269444d1\n3df24632b78d8b68\n92c2ec5401269123\nec54934c3b1bce0e\n157017e8024bb018\ncaa81f6886d04aa3\n87001a0f89ddc242\nc986cf8263cfa593\nfc7021745be45d52\n"
	.text
	.globl	_start
_start:	li	s9, 0
1:	fsrm	t0, s9			# the mode before it
	li	s4, 1
	beqz	s9, 2f
	addi	t1, s9, -1
	bne	t0, t1, fail
2:	call	sweep
	addi	s9, s9, 1
	li	t0, 5
	bne	s9, t0, 1b
	li	s4, 2
	fsrmi	3			# up, and an instruction's own mode before it
	fsflags	zero
	li	t0, 1
	fcvt.d.w	fa0, t0
	li	t0, 3
	fcvt.d.w	fa1, t0
	li	s2, 0
	.irp	m, rne, rtz, rdn, rup, rmm, dyn
	fdiv.d	fa2, fa0, fa1, \m
	fneg.d	fa3, fa0
	fdiv.d	fa3, fa3, fa1, \m
	.irp	f, fa2, fa3
	fmv.x.d	t0, \f
	andi	t0, t0, 3
	slli	s2, s2, 4
	add	s2, s2, t0
	.endr
	.endr
	li	t0, 0x111112211121	# a third ends with 1, or 2 where the mode goes away from zero
	bne	s2, t0, fail
	li	s4, 3
	frcsr	t0
	li	t1, 0x61
	bne	t0, t1, fail
	li	s4, 4			# 2.5 by each
	li	t0, 0x4004000000000000
	fmv.d.x	fa0, t0
	li	s2, 0
	.irp	m, rne, rtz, rdn, rup, rmm, dyn
	fcvt.w.d	t0, fa0, \m
	slli	s2, s2, 4
	add	s2, s2, t0
	.endr
	li	t0, 0x222333
	bne	s2, t0, fail
	li	s4, 5			# a mode that is none is no fault but where it is read
	fsrmi	5
	fadd.d	fa1, fa0, fa0, rdn
	fcvt.w.d	t0, fa1, rne
	li	t1, 5
	bne	t0, t1, fail
	frrm	t0
	bne	t0, t1, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s4
	li	a7, 93
	ecall
