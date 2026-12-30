// Nothing asked of .got: the sections stand all the same. No section to be written, so one number fewer before the weak symbol's.
	.text
	nop
	.weak	absent
	.section .rodata, "a"
	.balign	8
	.xword	absent
