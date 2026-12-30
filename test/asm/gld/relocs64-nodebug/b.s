	.text
	nop
	.globl far
far:	movq $.Lown, %rax
	movq $other+2, %rax
	call _start
	ret
	.hidden far
	.globl small
small = 0x77
	.section .rodata.str1.1,"aMS",@progbits,1
	.string "first"
.Lown:	.string "word"
	.data
	.byte 1
other:	.quad other
	.quad small
	.section .debug_ours,"",@progbits
	.quad other
	.section .gone,"a"
	.quad other
