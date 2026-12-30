# needed by lib_3 alone, which stands behind it
	.text
	.globl second
second:	ret
	.section .rodata,"a",@progbits
	.byte 1
