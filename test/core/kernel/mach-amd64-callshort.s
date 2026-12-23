# amd64 on the flat dialect (doc/core/SPEC.md §46.9): a readv that reads nothing (the end of /dev/null) leaves bytes with no value in its buffer as they were: a read of
# them traps by name.
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$128, %rsp
	movl	$-100, %edi
	leaq	name(%rip), %rsi
	xorl	%edx, %edx
	movl	$257, %eax
	syscall
	movl	%eax, %edi
	fnstenv	(%rsp)
	leaq	12(%rsp), %rax
	movq	%rax, 64(%rsp)
	movq	$16, 72(%rsp)
	leaq	64(%rsp), %rsi
	movl	$1, %edx
	movl	$19, %eax
	syscall
	movl	%eax, %edi
	movl	12(%rsp), %ecx
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start

	.section	.rodata
name:	.asciz	"/dev/null"
