// An absolute symbol's value stands as it is, but at an odd place it is relocated all the same; a script's names, by where they are given.
	.text
	.globl	base
base:	nop
	.data
	.balign	8
	.xword	nine, seven, inside, outside, alias, sum
	.byte	1
	.xword	nine
seven = 7
