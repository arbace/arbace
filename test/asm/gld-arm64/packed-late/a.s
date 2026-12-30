// Laid out again and again .relr.dyn asks for 8, 7, 6, 5, 4, 3 and 2 words, by the distances the script makes of its size. From the seventh layout on ld
// lets it grow only: 3 words, the last empty.
	.text
here:	nop
	.data
	.balign	8
	.xword	here, here
	.section .far1, "aw"
	.balign	8
	.xword	here
	.section .far2, "aw"
	.balign	8
	.xword	here
	.section .far3, "aw"
	.balign	8
	.xword	here
	.section .far4, "aw"
	.balign	8
	.xword	here
	.section .far5, "aw"
	.balign	8
	.xword	here
	.section .far6, "aw"
	.balign	8
	.xword	here
