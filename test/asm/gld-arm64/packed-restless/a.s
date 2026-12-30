// As packed-shrinks, but two words ask for three and three for two: no size answers itself.
	.text
here:	nop
	.section .near, "aw"
	.balign	8
	.xword	here
	.data
	.balign	8
	.xword	here, 0, here
