// An absolute symbol's value at an even place: in a section aligned to 2 it stands as it is, in one aligned to 1 it is relocated all the same.
	.text
	nop
	.section .loose, "aw"
	.xword	level, level + 2
	.section .pairs, "aw"
	.balign	2
	.hword	1
	.xword	level
	.globl	level
level = 0x40
