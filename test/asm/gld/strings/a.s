# strings at an alignment of their own, and strings of wider characters
	.section .rodata.str1.8,"aMS",@progbits,1
	.balign 8
.LC0:	.string "eight or more"
	.balign 8
.LC1:	.string "more"
	.balign 8
.LC2:	.string "of these 16 byt"
	.string "or more"
	.section .rodata.str4.4,"aMS",@progbits,4
	.balign 4
.LW0:	.long 0x61, 0x62, 0x63, 0
.LW1:	.long 0x62, 0x63, 0
	.text
	.globl _start
_start:	ret
	.data
	.quad .LC0, .LC1, .LC2, .LW0, .LW1
