	.section .rodata.str1.8,"aMS",@progbits,1
	.balign 8
.LC0:	.string "or more"
	.balign 8
.LC1:	.string "eight or more"
	.balign 8
.LC2:	.string "a new one"
	.section .rodata.str4.4,"aMS",@progbits,4
	.balign 4
.LW0:	.long 0x63, 0
	.data
	.quad .LC0, .LC1, .LC2, .LW0
