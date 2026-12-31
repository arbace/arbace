// Guarded functions as LLVM writes them for AArch64, the two halves of a read apart. Our own, for guard-check (EPL-1.0).
	.text
	.globl one
	.type one, %function
one:	sub sp, sp, #64
	adrp x8, __stack_chk_guard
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
	ldr x8, [x8, :lo12:__stack_chk_guard]
	str x8, [sp, #24]
	bl away
	adrp x9, __stack_chk_guard
	adrp x8, __stack_chk_guard
	ldr x10, [sp, #24]
	ldr x8, [x8, :lo12:__stack_chk_guard]
	ldr x9, [x9, :lo12:__stack_chk_guard]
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
