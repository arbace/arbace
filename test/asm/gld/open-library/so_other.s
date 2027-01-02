# the other library: what a library or a program finds there
	.text
	.irp n, other_call, other_both, other_taken, other_compared, __tls_get_addr
	.globl \n
	.type \n, @function
\n:
	leaq word(%rip), %rax
	ret
	.size \n, .-\n
	.endr
	.data
	.p2align 5
	.globl other_word
	.type other_word, @object
other_word: .quad 1, 2
	.size other_word, 16
	.globl real_name
	.type real_name, @object
real_name: .long 3
	.size real_name, 4
	.weak other_name
	.set other_name, real_name
	.globl far_name
	.type far_name, @object
far_name: .long 3
	.size far_name, 4
	.weak near_name
	.set near_name, far_name
	.hidden word
	.globl word
word: .long 4
	.globl asks_program
	.type asks_program, @object
	.p2align 3
asks_program: .quad of_program, unfound
	.size asks_program, 16
	.weak unfound
	.weak of_program
	.section .rodata, "a"
	.p2align 4
	.quad 1
	.globl other_fixed
	.type other_fixed, @object
other_fixed: .quad 5, 6, 7
	.size other_fixed, 24
	.section .tdata, "awT", @progbits
	.globl other_thread
	.type other_thread, @object
	.p2align 3
other_thread: .quad 9
	.size other_thread, 8
