// -X: which local names stay in the table.
	.text
.Lkept: nop
Lplain:	nop
prefix_.L3: nop
	.section .rodata.str, "aMS", %progbits, 1
.Ltext:	.asciz	"x"
own:	.asciz	"yx"
	.data
	.word	.Lkept - ., .Ltext - ., own - .
.Lin_data: .word .Lin_data - .
