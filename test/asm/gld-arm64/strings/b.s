	.section .rodata.str, "aMS", %progbits, 1
.Lone:	.asciz	"bour"
.Ltwo:	.asciz	"quay"
	.text
	adrp	x0, .Lone
	add	x0, x0, :lo12:.Lone
	.data
	.balign	8
	.xword	.Ltwo, .Lone
	.xword	.Ltwo - .
	.section .rodata.eights, "aM", %progbits, 8
.Leight: .xword	8
	.text
	adrp	x3, .Leight
	ldr	x3, [x3, :lo12:.Leight]
