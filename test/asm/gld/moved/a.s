# Our own writing: a program that moves itself: places that hold an address, of a name, of a section, of what the script and the linker name, and places that hold a number.
	.globl _start, _init, _fini
	.text
_start:	lea x(%rip), %rax
	lea _DYNAMIC(%rip), %rsi
	mov %fs:t@tpoff, %eax
	lea __init_array_start(%rip), %rax
	ret
	.section .init,"ax",@progbits
_init:	ret
	.section .fini,"ax",@progbits
_fini:	ret
	.section .init_array,"aw",@init_array
	.quad _start
	.section .fini_array,"aw",@fini_array
	.quad _start
	.section .rodata,"a",@progbits
	.quad 5
	.data
	.quad 1, x, number, there, size
	.byte 0
	.quad x + 3, _DYNAMIC, __init_array_start, nowhere, .data + 9
	.set number, 77
	.weak nowhere
	.section .tbss,"awT",@nobits
t:	.zero 4
	.section .note.GNU-stack,"",@progbits
