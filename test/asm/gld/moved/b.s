	.globl x, there, size
	.set size, 99
	.section .data.rel.ro,"aw",@progbits
	.align 8
	.quad x, names, names + 4
	.section .rodata.str1.1,"aMS",@progbits,1
names:	.string "abc"
	.string "abd"
	.data
there:	.quad there
	.bss
	.align 16
x:	.zero 8
	.section .note.GNU-stack,"",@progbits
