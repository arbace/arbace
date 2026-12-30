// The table of packed places moves the places it tells of: laid out without it they need three words, with three of them only two. Does it shrink?
	.text
here:	nop
	.section .near, "aw"
	.balign	8
	.xword	here
	.data
	.balign	8
	.xword	here, here
