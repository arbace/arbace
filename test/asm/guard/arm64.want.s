// Guarded functions that read the guard behind sp_el0. Our own, for guard-check (EPL-1.0).
	.text
	.globl one
	.type one, %function
one:	sub sp, sp, #64
	mrs x8, sp_el0
	mov x0, sp
	stp x29, x30, [sp, #32]
	mov x2, #256
	mrs x9, sp_el0
	mrs x9, daif
	msr daifset, #3
	msr daif, x9
	msr daifclr, #1
	dmb ishst
	dsb sy
	isb
	ldr x8, [x8, #2112]
	str x8, [sp, #24]
	bl away
	mrs x9, sp_el0
	mrs x8, sp_el0
	ldr x10, [sp, #24]
	ldr x8, [x8, #2112]
	ldr x9, [x9, #2112]
	cmp x8, x10
	b.ne 1f
	cbz x9, 1f
	ldp x29, x30, [sp, #32]
	add sp, sp, #64
	ret
1:	bl __stack_chk_fail
	.size one, .-one
	.section .text.two,"ax",%progbits
	.globl two
	.type two, %function
two:	adrp x8, word
	ldr x0, [x8, :lo12:word]
	b away
	.size two, .-two
