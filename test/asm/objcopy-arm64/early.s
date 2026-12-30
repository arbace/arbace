// An object whose names all get a word before them, whose loaded sections do, and which loses its note. Arbace's own, EPL-1.0.
	.file	"early.c"
	.section .note.gnu.property, "a", %note
	.balign	8
	.long	4, 16, 5
	.asciz	"GNU"
	.long	0xc0000000, 4, 3, 0
	.text
	.globl	begin
begin:	adr	x0, table
	bl	elsewhere
	ret
	.section .rodata.few, "a"
table:	.xword	begin, .told
	.section .rodata.str, "aMS", %progbits, 1
.told:	.asciz	"early"
	.section .aside, ""
	.xword	table
	.comm	space, 8, 8
