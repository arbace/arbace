	.text
	.weak	absent
	adrp	x2, :got:absent
	ldr	x2, [x2, :got_lo12:absent]
	.data
	.word	3
