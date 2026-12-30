/* In two files. */
	.section unwanted, "a"
here:	.long 3
	.section .debug_info, ""
	.long 0x66666666
	.quad here, here
