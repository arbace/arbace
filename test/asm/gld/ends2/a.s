# a name ld takes for an end, inside a section: only what stands behind that section keeps the one before
	.text
	.globl _start
_start:	ret
	.section .s1,"aw",@progbits
	.quad 1
	.section .s2,"aw",@progbits
	.quad 2
	.section .s3,"aw",@progbits
	.quad 3
