# the input of the scripts beside it, each of which must end the link by name (test/asm/gld_check.ae)
	.text
	.globl _start
_start:	ret
	.data
	.long 1
	.section .extra,"a",@progbits
	.byte 2
