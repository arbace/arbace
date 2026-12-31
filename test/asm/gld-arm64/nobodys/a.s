// Two weak symbols nobody defines, one protected and one that others may see: addresses, an entry of .got, places near the first, and distances to the second where nothing is loaded.
	.weak	guarded, seen
	.protected	guarded
	.text
	adrp	x3, guarded
	add	x3, x3, :lo12:guarded
	bl	guarded
	adrp	x4, :got:guarded
	ldr	x4, [x4, :got_lo12:guarded]
	b.ne	seen
	tbnz	w4, 9, seen
	.data
	.balign	8
	.xword	guarded, guarded + 24, seen
	.word	guarded - .
	.section .debug_note, ""
	.word	seen - .
	.xword	seen - . + 6
	.xword	seen
	.data				// in what is written to, a distance to the second too, and its page
	.word	seen - . + 2
	.xword	seen - .
	adrp	x5, seen
	adr	x6, seen
	ldr	x7, seen
