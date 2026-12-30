/* Aligned. */
	.irp n, .text, .init, .fini, .text.own, own
	.section \n, "ax"
	.balign 16
	.long 0x11111111
	.endr
	.section told, "a"
	.balign 8
	.long 0x11111111
