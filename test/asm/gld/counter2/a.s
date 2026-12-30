# the counter and the place of the next section, after sections out of memory and statements between them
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
	.section .a9,"a",@progbits
	.zero 3
