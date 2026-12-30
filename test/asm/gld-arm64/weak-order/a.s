// The numbers of undefined weak symbols, which their relocations keep though the table itself is discarded; the order of the relocations.
	.text
	nop
	.weak	plum, fig, quince, medlar, sloe, damson, bilberry, rowan, elder
	.data
	.balign	8
	.xword	plum, fig, quince, medlar, sloe, damson, bilberry, rowan, elder
	.xword	quince + 16, plum, 0, quince
	.weak	veiled			// hidden: no number, 0
	.hidden	veiled
	.xword	veiled
	.word	rowan - ., 0x77		// a distance to nothing
