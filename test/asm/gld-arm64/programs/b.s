	.text
	.balign	4
	.globl	lib_b
	.type	lib_b, %function
lib_b:
	stp	x29, x30, [sp, #-16]!
	bl	inside
	bl	lib_open
	ldp	x29, x30, [sp], #16
	ret
	.size	lib_b, .-lib_b
	.section .places, "a"
	.long	lib_b - ., beside - .
	.text
	.type	beside, %function
beside:	cbz	x0, lib_b
	ret
	.size	beside, .-beside
