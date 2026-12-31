# Our own, for gld-check: an object more aligned than any other, of zeros.
	.section .tbss,"awT",@nobits
	.balign 128
	.globl e
	.type e,@object
e:	.zero 12
	.size e,12
	.section .tdata,"awT",@progbits
	.byte 1,2,3
	.bss
	.zero 40
	.section .rodata
	.long 1
