	.section .rodata.str1.1,"aMS",@progbits,1
.LC0:	.string "not a long tail"
.LC1:	.string "one"
.LC2:	.string "none"
.LC3:	.string "a tail"
.LC4:	.string "ne"
	.section .rodata.cst16,"aM",@progbits,16
	.balign 16
.Lk0:	.quad 5, 6
.Lk1:	.quad 1, 2
	.section .odd,"aM",@progbits,24
	.balign 16
	.quad 1, 2, 3
	.section .rodata.tab,"aM",@progbits,8
	.quad .LC0
	.quad .LC0
	.data
	.quad .LC0, .LC1, .LC2, .LC3, .LC4, .Lk0, .Lk1
	.section .comment,"MS",@progbits,1
	.string "made by hand"
	.string "hand"
