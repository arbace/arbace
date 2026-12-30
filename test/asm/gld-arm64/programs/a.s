// A shared object for programs: which tables does ld make, what stands in .got, and where do they stand in a file that isn't cut into pages?
	.text
	.macro fn name, n
	.balign	16
	.globl	\name
	.type	\name, %function
\name:
	.rept \n
	add	x0, x0, #1
	.endr
	ret
	.size	\name, .-\name
	.endm
	fn	lib_open, 1
	fn	lib_close, 2
	fn	inside, 3
	.weak	open
	.set	open, lib_open
	.irp n, 0, 1, 2, 3, 4, 5, 6, 7, 8
	fn	lib_n\n, 1
	.endr
	.globl	lib_page
	.type	lib_page, %function
lib_page:
	adr	x0, shared_page
	adr	x1, spare_page + 0x20
	adrp	x2, said
	add	x2, x2, :lo12:said
	ldr	w3, [x2, :lo12:said]
	b	lib_b
	.size	lib_page, .-lib_page
	.hidden	shared_page
	.hidden	spare_page
	.section .rodata, "a"
	.balign	4
said:	.long	shared_page - ., lib_b - ., 7
	.section .note.own, "a", %note
	.balign	4
	.long	4, 4, 1
	.asciz	"Own"
	.long	0x20261229
