# functions with frames of several paddings, names that end alike, and one that isn't exported
	.text
	.macro fn name, n
	.globl \name
	.type \name, @function
\name:
	.cfi_startproc
	.rept \n
	nop
	.cfi_adjust_cfa_offset 8
	.endr
	ret
	.cfi_endproc
	.size \name, .-\name
	.endm
	fn lib_open, 1
	fn lib_close, 2
	fn lib_read, 3
	fn inside, 4
	.weak open
	.set open, lib_open
	.weak close
	.set close, lib_close
	.weak read
	.set read, lib_read
	.irp n, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9
	fn lib_n\n, 1
	.endr
	.section .rodata, "a"
	.long shared_page - ., lib_b - .
	.section .note.own, "a", @note
	.long 4, 4, 1
	.asciz "Own"
	.long 0x20261226
