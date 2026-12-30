# A guarded function as gcc reads the guard, a byte of nothing behind each: movq into two registers, cmpq and subq by it; a function without; one whose section has its guard at its very end. Our own, for guard-check (EPL-1.0).
	.text
	.globl one
	.type one, @function
one:	subq $24, %rsp
	movq %gs:guard(%rip), %rax; nop
	movq %rax, 16(%rsp)
	movq %rsp, %rdi
	callq away
	movq %gs:guard(%rip), %r9; nop
	cmpq 16(%rsp), %r9
	jne 1f
	movq 16(%rsp), %rcx
	cmpq %gs:guard(%rip), %rcx; nop
	jne 1f
	subq %gs:guard(%rip), %rcx; nop
	jne 1f
	addq $24, %rsp
	retq
1:	callq __stack_chk_fail
	.size one, .-one
	.type bare, @function
bare:	movq %gs:40, %rax
	movl $7, %ecx
	retq
	.size bare, .-bare
	.section .text.two,"ax",@progbits
	.globl two
	.type two, @function
two:	callq __stack_chk_fail
	movq %gs:guard(%rip), %rbx; nop
	.size two, .-two
