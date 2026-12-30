// Merged strings reached through the section's symbol and a distance, and by a name of their own: by page and rest, by distance, by address.
	.section .rodata.str, "aMS", %progbits, 1
.Lone:	.asciz	"harbour"
.Ltwo:	.asciz	"a long harbour"
.Lthree: .asciz	"quay"
	.text
	adrp	x0, .Lone
	add	x0, x0, :lo12:.Lone
	adrp	x1, .Ltwo + 2
	add	x1, x1, :lo12:.Ltwo + 2
	adr	x2, .Lthree
	.data
	.balign	8
	.xword	.Lone, .Ltwo, .Lthree, .Ltwo + 3
	.word	.Lone - ., .Ltwo - ., .Lthree + 1 - .
