// Which addresses go to .relr.dyn and which to .rela.dyn: by the place, by the section's alignment, by the symbol.
	.text
	.globl	seen, veiled
	.hidden	veiled
	.weak	faint
seen: veiled: faint: near:
	nop
	.data
	.balign	8
	.xword	near, seen, veiled, faint, near + 4, seen - 1
	.byte	1
	.xword	near			// an odd place
	.byte	2
	.xword	seen			// an even one again, no multiple of 8
	.section .pairs, "aw"
	.balign	2
	.hword	7
	.xword	seen
