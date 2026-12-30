/* Fewer of the first, none of the second and third, another bit of the last. */
	.section .note.gnu.property, "a", %note
	.balign 8
	.long 4, 32, 5
	.asciz "GNU"
	.long 0xc0000002, 4, 2, 0
	.long 0xc0010002, 4, 4, 0
