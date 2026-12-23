# amd64 on the flat dialect (doc/core/SPEC.md §44.14): sigaltstack asked for the stack that was, into the program's code: the judge's own store, held off the code
# by name as every call's is (Linux: EFAULT, 14)
# exit: 14
	.text
	.globl	_start
_start:	movl	$10, %edi
	leaq	act(%rip), %rsi
	xorl	%edx, %edx
	movl	$8, %r10d
	movl	$13, %eax
	syscall
	xorl	%edi, %edi
	leaq	_start(%rip), %rsi
	movl	$131, %eax
	syscall
	movq	%rax, %rdi
	negq	%rdi
	movl	$60, %eax
	syscall
	ud2
handler:
	ret
restorer:
	movl	$15, %eax
	syscall
	ud2
	.data
	.p2align 3
act:	.quad	handler, 0x4000000, restorer, 0
