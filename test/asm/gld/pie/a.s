# a position-independent output without anything dynamic: hidden symbols, some called; two of the library's three members are needed
	.section .head.text,"ax",@progbits
	.globl _start
	.hidden called, plain, taken
_start:	call called
	lea plain(%rip), %rax
	call from_lib
	call taken
	.weak nobody
	ret
	.text
	.globl called, plain, open
called:	ret
plain:	ret
open:	ret
	.section .bss,"aw",@nobits
	.zero 24
