// The same output section, once from an input aligned to 1.
	.text
here:	nop
	.section .bytes, "aw"
	.xword	here, seen
	.section .pairs, "aw"
	.xword	here
