	.text
	.globl	middle
	.balign	32
	bl	begin
middle:	ret
	ldr	x0, table
	adr	x1, table + 1
	adrp	x2, table
	ldrb	w3, [x2, :lo12:table + 3]
	ldrh	w3, [x2, :lo12:table + 6]
	ldr	w3, [x2, :lo12:table + 12]
	ldr	x3, [x2, :lo12:table + 8]
	ldr	q3, [x2, :lo12:table + 16]
	add	x2, x2, :lo12:table + 5
	.section .late, "ax"
	.balign	64
	bl	middle
	.data
	.balign	16
	.globl	table
table:	.zero	32
	.xword	begin - ., middle - .
	.word	begin - .
