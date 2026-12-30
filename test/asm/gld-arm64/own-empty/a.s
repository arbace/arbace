// What does an empty section of ld's own leave of itself where it stands beside others: its alignment, its flags, its type? One byte beside each.
	.text
	nop
	.section .beside0, "a"
	.byte	1
	.section .beside1, "a"
	.byte	2
	.section .beside2, "a"
	.byte	3
	.section .beside4, "a"
	.byte	5
	.section .beside5, "a"
	.byte	6
	.section .beside6, "a"
	.byte	7
	.section .beside7, "a"
	.byte	8
	.section .zeros, "a", %nobits
	.skip	3
