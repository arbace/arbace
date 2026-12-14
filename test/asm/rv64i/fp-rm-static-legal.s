# rv64i's program (RV7's torture triage; the Mac's review 611): fp-rm-static-illegal.s's twin, the same fadd.d ft1, ft0, ft0
# written as its word with rm 000 (rne) in place of the reserved 101: it runs through on both routes (the eval decodes the
# word's bits, `(.word 0x020000d3)`), so the twin's SIGILL is the rounding mode's (controls c22, c23)
# exit: 1
	.text
	.globl	_start
_start:
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft0, t0
	.word	0x020000d3
	li	t1, 0x4000000000000000
	fmv.x.d	t2, ft1
	bne	t1, t2, bad
	li	a0, 1
	li	a7, 93
	ecall
bad:	li	a0, 2
	li	a7, 93
	ecall
