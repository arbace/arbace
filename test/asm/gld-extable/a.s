# an exception table out of its order: each entry the distances to a place and to its handler, and a word of data
	.text
	.globl _start
_start:	nop
1:	nop
2:	nop
3:	ret
9:	ret
	.section __ex_table,"a",@progbits
	.balign 4
	.long 3b - ., 9b - ., 7
	.long 1b - ., 3b - ., -2
	.long 2b - ., 9b - ., 5
	.data
	.globl main_extable_sort_needed
main_extable_sort_needed:	.long 1
