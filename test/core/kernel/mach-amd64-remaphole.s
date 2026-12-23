# amd64 on the flat dialect (doc/core/SPEC.md §46.9): mremap moves a page in which bytes with no value stand: a trap by name there, where they would be moved unseen.
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	xorl	%edi, %edi
	movl	$4096, %esi
	movl	$3, %edx
	movl	$0x22, %r10d
	movq	$-1, %r8
	xorl	%r9d, %r9d
	movl	$9, %eax
	syscall
	movq	%rax, %rdi
	fnstenv	(%rdi)
	movl	$4096, %esi
	movl	$1048576, %edx
	movl	$1, %r10d
	movl	$25, %eax
	syscall
	movl	12(%rax), %ecx
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
