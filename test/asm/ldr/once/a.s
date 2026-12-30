# a kernel module's parts: one .gnu.linkonce section alone is a section as any
	.text
	.globl init
init:	ret
	.data
	.long 7
	.section .modinfo,"a",@progbits
	.asciz "license=GPL"
	.section .note.GNU-stack,"",@progbits
