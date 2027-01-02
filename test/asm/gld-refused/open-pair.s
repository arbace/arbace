	.text
	.globl _start
_start:
	leaq each@TLSGD(%rip), %rdi
	.weak each
