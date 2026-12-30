// .got and .got.plt: what ld puts there of itself, an entry for each symbol asked for, how each is filled.
	.text
	.globl	seen
	.weak	absent, absent_too
seen:	nop
near:	adrp	x0, :got:absent_too
	ldr	x0, [x0, :got_lo12:absent_too]
	adrp	x1, :got:seen
	ldr	x1, [x1, :got_lo12:seen]
	adrp	x2, :got:absent
	ldr	x2, [x2, :got_lo12:absent]
