// What the addresses in a discarded section leave in .rela.dyn: room for those by a symbol that isn't local, nothing for the others.
	.text
	.globl	seen
	.hidden	veiled
	.globl	veiled
	.weak	faint
seen: veiled: faint: near:
	nop
	.section .unwanted, "aw"
	.xword	seen			// room
	.xword	near, near		// none
	.xword	veiled, faint		// room, twice
	.xword	seen - .		// none
	.word	seen - .		// none
	.section .unwanted, "", %progbits, unique, 2
	.xword	seen			// none: not loaded
	.data
	.balign	8
	.xword	seen
