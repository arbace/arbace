# a library that keeps its names to itself but those a list says
	.text
	.globl main_way
	.type main_way, @function
main_way:
	call replaced@PLT
	call kept@PLT
	movq replaced@GOTPCREL(%rip), %rax
	movq kept@GOTPCREL(%rip), %rcx
	movq kept_word@GOTPCREL(%rip), %rdx
	movq listed_word@GOTPCREL(%rip), %rsi
	ret
	.irp n, replaced, kept
	.globl \n
	.type \n, @function
\n:	ret
	.size \n, .-\n
	.endr
	.data
	.irp n, kept_word, listed_word, listed_too
	.globl \n
	.type \n, @object
\n:	.quad \n
	.size \n, 8
	.endr
	.globl shut_word
	.protected shut_word
	.type shut_word, @object
shut_word: .quad shut_word, listed_word, kept_word
	.size shut_word, 24
	.section .rodata, "a"
	.quad 9
	.text
	.globl asks
	.type asks, @function
asks:	movq whoever_loads@GOTPCREL(%rip), %rax
	jmp whoever_calls@PLT
	.size asks, .-asks
