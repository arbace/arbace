# how the location counter goes on after sections that are not in memory, or stand at an address of their own
	.text
	.globl _start
_start:	ret
	.section .n1,"",@progbits
	.zero 3
	.section .n2,"",@progbits
	.zero 3
	.section .n3,"",@progbits
	.zero 3
	.section .n4,"",@progbits
	.zero 3
	.section .a1,"a",@progbits
	.zero 3
	.section .a2,"a",@progbits
	.zero 3
	.section .z1,"",@progbits
	.zero 5
