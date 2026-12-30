# what the files use of x86-64: one property, or two; the one both speak of stays, with the bits of both
.globl fa
fa: nop
	.section .note.gnu.property,"a",@note
	.balign 8
	.long 4, 32, 5
	.asciz "GNU"
	.long 0xc0010001, 4, 1, 0
	.long 0xc0010002, 4, 1, 0
