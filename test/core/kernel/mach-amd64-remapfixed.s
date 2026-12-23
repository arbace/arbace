# amd64 on the flat dialect (doc/core/SPEC.md §44.13): mremap with MREMAP_FIXED, which Linux moves to the place given and crt refuses (EINVAL): a trap by name.
# exit: 0
	.text
	.globl	_start
_start:	xorl	%edi, %edi
	movl	$8192, %esi
	movl	$3, %edx
	movl	$0x22, %r10d
	movq	$-1, %r8
	xorl	%r9d, %r9d
	movl	$9, %eax
	syscall
	movq	%rax, %rdi
	leaq	4096(%rax), %rbx
	movl	$4096, %esi
	movl	$4096, %edx
	movl	$3, %r10d
	movq	%rbx, %r8
	movl	$25, %eax
	syscall
	xorl	%edi, %edi
	cmpq	%rbx, %rax
	setne	%dil
	movl	$60, %eax
	syscall
