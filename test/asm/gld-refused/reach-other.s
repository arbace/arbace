	.text
	addq own@GOTPCREL(%rip), %rax
	.data
own:	.quad 1
	.section .note.GNU-stack,"",@progbits
