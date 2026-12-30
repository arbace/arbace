/* Two notes in one section, a compiler's and behind it an assembler's, whose properties don't come by their numbers. */
	.section .note.gnu.property, "a", %note
	.balign 8
	.long 4, 16, 5
	.asciz "GNU"
	.long 0xc0000002, 4, 3, 0
	.long 4, 32, 5
	.asciz "GNU"
	.long 0xc0010002, 4, 1, 0
	.long 0xc0010001, 4, 8, 0
