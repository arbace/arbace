# gaps: the script's patterns, no-operations in code without one, zeros elsewhere, and data put by the script
	.section .t1,"ax",@progbits
	.globl _start
_start:	ret
	.balign 32
	.byte 0xc3
	.section .t2,"ax",@progbits
	ret
	.section .t3,"ax",@progbits
	ret
	.section .d1,"aw",@progbits
	.byte 1
