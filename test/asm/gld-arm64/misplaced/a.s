// The alignment written for a section that stands where its script puts it, at an address without the alignment its input asks for.
	.irp	n, half, quarter, none, whole
	.section .\n, "aw"
	.balign	16
	.word	1
	.endr
