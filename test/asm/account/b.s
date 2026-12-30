# its second: code that begins at 16, a string the first has too, and data that carry the image of c.s and d.s between bytes of their own
	.text
	.balign	16
	jmp	_start
	.section .rodata.str,"aMS",@progbits,1
	.string	"shared"
	.string	"only-bb"
	.data
	.byte	7, 7, 7
	.byte	1, 0, 3, 0, 0, 0, 0, 0, 5, 6
	.byte	9
	.section .note.GNU-stack,"",@progbits
