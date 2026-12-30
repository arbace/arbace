/* One group in both files, one in this file alone, and debugging information that speaks of each. */
	.section .text.both, "axG", %progbits, both, comdat
	.weak both
both:	nop
	.section .rodata.both, "aG", %progbits, both, comdat
	.long 1
	.section .text.lone, "axG", %progbits, lone, comdat
	.weak lone
lone:	nop
	nop
	.data
	.quad both, lone
