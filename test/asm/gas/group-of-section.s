# gas: --64
# (asm-cures-1230) A group named by a section's name, which nothing else names: the section's symbol stands in the table for it, whether the section comes before the group or behind it.
	.section before, "ax"
	ret
	.section .text.other, "axG", @progbits, before, comdat
	nop
	.section .text.third, "axG", @progbits, behind, comdat
	nop
	.section behind, "ax"
	ret
