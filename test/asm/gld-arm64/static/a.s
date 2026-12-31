// A static program at a place of its own: how does ld reach data, zeros, lists and names nobody defines, and what does a table of places hold?
	.text
	.globl	_start
	.type	_start, %function
_start:
	mov	x0, sp
	adrp	x1, own_table
	add	x1, x1, :lo12:own_table
	ldr	x2, [x1, #8]
	adrp	x3, zeros
	str	x2, [x3, :lo12:zeros]
	adrp	x4, small
	ldrb	w5, [x4, :lo12:small]
	ldrh	w5, [x4, :lo12:small + 2]
	bl	helper
	bl	absent
	cbz	x0, _start
	adrp	x6, absent
	add	x6, x6, :lo12:absent
	adr	x7, _start
	b	leave
	.size	_start, .-_start
	.weak	absent
	.section .rodata, "a"
	.balign	8
own_table:
	.xword	_start, zeros + 16, helper, absent, absent + 8
	.word	helper - ., 7
	.section .init_array, "aw", %init_array
	.balign	8
	.xword	helper
	.section .init_array.00300, "aw", %init_array
	.balign	8
	.xword	leave
	.data
	.balign	8
	.globl	small
small:	.byte	1, 2, 3, 4, 5, 6, 7, 8
	.xword	small + 4, first_of_list, last_of_list
	.bss
	.balign	16
	.globl	zeros
zeros:	.zero	40
