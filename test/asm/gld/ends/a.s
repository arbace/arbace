# the names ld takes for an end: whose section the symbols assigned beside them have
	.text
	.globl _start
_start:	nop
	.globl start
start:	ret
	.section .s1,"aw",@progbits
	.quad 1
	.section .s2,"aw",@progbits
	.quad 2
	.section .s3,"aw",@progbits
	.quad 3
	.section .s4,"aw",@progbits
	.quad 4
	.section .s5,"aw",@progbits
	.quad 5
	.section .s6,"aw",@progbits
	.quad 6
