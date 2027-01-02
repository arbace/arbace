	.text
	.globl near
near:
	leaq own_word(%rip), %rax
	.data
	.globl own_word
own_word: .quad 1
