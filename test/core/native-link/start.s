# Our own writing: the start of the program of native-link-check, and its one system call beside the exit.
	.text
	.globl	_start
	.type	_start, @function
_start:
	xorl	%ebp, %ebp
	movq	%rsp, %rdi
	andq	$-16, %rsp
	call	run
	movl	%eax, %edi
	movl	$60, %eax
	syscall
	.size	_start, .-_start
	.globl	put
	.type	put, @function
put:
	movq	%rsi, %rdx
	movq	%rdi, %rsi
	movl	$1, %edi
	movl	$1, %eax
	syscall
	ret
	.size	put, .-put
