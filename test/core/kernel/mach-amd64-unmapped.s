# CRS23 row 12 (doc/core/SPEC.md §44.6): mprotect of a page munmap gave back, alone and after a mapped one: ENOMEM, the page before the hole made read-only all the same; then written: Linux ends with 139
# exit: 139
	.text
	.globl	_start
_start:	movl	$1, %r13d
	xorl	%edi, %edi
	movl	$0x2000, %esi
	movl	$3, %edx
	movl	$0x22, %r10d
	movq	$-1, %r8
	xorl	%r9d, %r9d
	movl	$9, %eax
	syscall
	movq	%rax, %r12
	leaq	0x1000(%r12), %rdi
	movl	$0x1000, %esi
	movl	$11, %eax
	syscall
	testq	%rax, %rax
	jnz	fail
	movl	$2, %r13d		# the hole alone
	leaq	0x1000(%r12), %rdi
	movl	$0x1000, %esi
	movl	$1, %edx
	movl	$10, %eax
	syscall
	cmpq	$-12, %rax
	jne	fail
	movl	$3, %r13d		# the page and the hole
	movq	%r12, %rdi
	movl	$0x2000, %esi
	movl	$1, %edx
	movl	$10, %eax
	syscall
	cmpq	$-12, %rax
	jne	fail
	movl	$4, %r13d		# the page is read-only
	movq	%r12, (%r12)
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
fail:	movq	%r13, %rdi
	movl	$60, %eax
	syscall
