	.text
	.globl one
	.type one, @function
one:	xorl %eax, %eax
	testl %edi, %edi
	je 1f
	jmp thunk
1:	call away
	jmp thunk
	.size one, .-one
	.type two, @function
two:	jmp piece_b
	.size two, .-two
	.section .init.text,"ax",@progbits
	.type three, @function
three:	movl $1, %eax
	jmp thunk
	.size three, .-three
	.data
	.quad thunk
