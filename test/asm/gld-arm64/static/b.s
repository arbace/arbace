	.text
	.globl	helper
	.type	helper, %function
helper:
	ldr	x9, near
	tbnz	x9, #3, 1f
	b.eq	leave
1:	ret
near:	.xword	small
	.size	helper, .-helper
	.globl	leave
	.type	leave, %function
leave:	mov	x8, #93
	svc	#0
	.size	leave, .-leave
	.section .init_array.00200, "aw", %init_array
	.balign	8
	.xword	leave
	.section .rodata.str1.1, "aMS", %progbits, 1
	.asciz	"own", "words", "own"
	.data
	.balign	4
	.word	small - .
