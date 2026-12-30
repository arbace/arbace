/* The second of the group is gone, with its symbol. */
	.section .rodata.both, "aG", %progbits, both, comdat
	.long 2
	.section .text.both, "axG", %progbits, both, comdat
	.weak both
both:	nop
	.section .rodata.more, "a"
	.long 3
	.data
	.quad both
