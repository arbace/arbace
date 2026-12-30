# A guarded function as LLVM writes it, the guard at a number that says itself: movq into two registers, cmpq and subq by it; a function without; one whose section has its guard at its very end. Our own, for guard-check (EPL-1.0).
	.text
	.globl one
	.type one, @function
one:	subq $24, %rsp
	movq %gs:305419896, %rax
	movq %rax, 16(%rsp)
	movq %rsp, %rdi
	callq away
	movq %gs:305419896, %r9
	cmpq 16(%rsp), %r9
	jne 1f
	movq 16(%rsp), %rcx
	cmpq %gs:305419896, %rcx
	jne 1f
	subq %gs:305419896, %rcx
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
	movq %gs:305419896, %rbx
	.size two, .-two
