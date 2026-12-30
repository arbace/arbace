# what the files use of x86-64, said by one of two: nothing is said of both
.globl fa
fa: nop
	.section .note.gnu.property,"a",@note
	.balign 8
	.long 4, 32, 5
	.asciz "GNU"
	.long 0xc0010001, 4, 1, 0
	.long 0xc0010002, 4, 1, 0
