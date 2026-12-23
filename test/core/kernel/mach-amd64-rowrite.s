# CRS23 row 12 (doc/core/SPEC.md §44.6): a page mmap gives readable alone, read and then written: Linux ends with 139
# exit: 139
	.text
	.globl	_start
_start:	movl	$1, %r13d
	xorl	%edi, %edi
	movl	$0x1000, %esi
	movl	$1, %edx
	movl	$0x22, %r10d
	movq	$-1, %r8
	xorl	%r9d, %r9d
	movl	$9, %eax
	syscall
	movq	%rax, %r12
	movq	(%r12), %rbx
	testq	%rbx, %rbx
	jnz	fail
	movq	%r12, 8(%r12)
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
fail:	movq	%r13, %rdi
	movl	$60, %eax
	syscall
