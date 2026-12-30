/* What fills the gaps before what the other file aligns, in code by its name and by its flags, and elsewhere. No script. */
	.irp n, .text, .init, .fini, .text.own, own
	.section \n, "ax"
	.byte 0x22, 0x22, 0x22
	.endr
	.section told, "a"
	.byte 0x22
