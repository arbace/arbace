# account's outer image, its first object: five bytes of code, two strings, no other contents
	.globl	_start
_start:	nop
	nop
	nop
	nop
	ret
	.section .rodata.str,"aMS",@progbits,1
	.string	"shared"
	.string	"only-a"
	.bss
	.zero	64
	.section .note.GNU-stack,"",@progbits
