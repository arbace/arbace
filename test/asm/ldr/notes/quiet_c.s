# what the files use of x86-64: one property, or two; the one both speak of stays, with the bits of both
.globl fc
fc: nop
	.section .note.gnu.property,"a",@note
	.balign 8
	.long 4, 16, 5
	.asciz "GNU"
	.long 0xc0010001, 4, 2, 0
