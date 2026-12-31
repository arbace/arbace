# Our own writing: addresses asked of a word of the linker's table, which it makes instructions of their own: names of places near and far, of numbers, of nothing.
	.globl _start, own, other
	.text
_start:	movq own@GOTPCREL(%rip), %rax
	movq __init_array_start@GOTPCREL(%rip), %r9
	movq nowhere@GOTPCREL(%rip), %rcx
	movq hid@GOTPCREL(%rip), %r15
	movq size@GOTPCREL(%rip), %rdx
	movq near@GOTPCREL(%rip), %rsi
	movq other@GOTPCREL(%rip), %rsp
	movq _end@GOTPCREL(%rip), %r12
	call hid
	call hid@PLT
	ret
	.weak nowhere, hid, __init_array_start, other
	.hidden hid, __init_array_start
	.section .init_array,"aw",@init_array
	.quad _start
	.section .rodata,"a",@progbits
	.quad 4
	.data
near:	.quad 5
own:	.quad 6
other:	.quad 7
	.bss
	.zero 8
	.section .note.GNU-stack,"",@progbits
