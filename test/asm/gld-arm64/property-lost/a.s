// One object without the note: no note, and no alignment of it.
	.text
	nop
	.section .note.gnu.property, "a"
	.balign	8
	.word	4, 16, 5
	.asciz	"GNU"
	.word	0xc0000000, 4, 3, 0
	.section .note.own, "a", %note
	.word	9
