	.text
	.globl short_one
	.hidden short_one
short_one:
	movq $short_one, %rax
	.globl start
start:
	ret
