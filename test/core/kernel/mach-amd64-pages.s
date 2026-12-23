# CRS23 row 12 (doc/core/SPEC.md §44.6): the permissions together: a page made read-only and read, one with none answers write's EFAULT and is given them back, one given back that mprotect answers ENOMEM, the page before it read-only after all, an atomic addition into it: Linux ends with 139
# exit: 139
	.text
	.globl	_start
_start:	movl	$1, %r13d
	xorl	%edi, %edi
	movl	$0x3000, %esi
	movl	$3, %edx
	movl	$0x22, %r10d
	movq	$-1, %r8
	xorl	%r9d, %r9d
	movl	$9, %eax
	syscall
	movq	%rax, %r12
	movq	$42, (%r12)
	movq	%r12, %rdi		# page 0 read-only, still read
	movl	$0x1000, %esi
	movl	$1, %edx
	movl	$10, %eax
	syscall
	testq	%rax, %rax
	jnz	fail
	cmpq	$42, (%r12)
	jne	fail
	movl	$2, %r13d		# page 1 with no permission: write(2) from it is EFAULT
	leaq	0x1000(%r12), %r14
	movq	%r14, %rdi
	movl	$0x1000, %esi
	movl	$0, %edx
	movl	$10, %eax
	syscall
	testq	%rax, %rax
	jnz	fail
	movl	$1, %edi
	movq	%r14, %rsi
	movl	$8, %edx
	movl	$1, %eax
	syscall
	cmpq	$-14, %rax
	jne	fail
	movl	$3, %r13d		# given its permissions back, written and read
	movq	%r14, %rdi
	movl	$0x1000, %esi
	movl	$3, %edx
	movl	$10, %eax
	syscall
	testq	%rax, %rax
	jnz	fail
	movq	%r14, 8(%r14)
	cmpq	%r14, 8(%r14)
	jne	fail
	movl	$4, %r13d		# page 2 given back: pages 1 and 2 are ENOMEM, and page 1 read-only
	leaq	0x1000(%r14), %rdi
	movl	$0x1000, %esi
	movl	$11, %eax
	syscall
	testq	%rax, %rax
	jnz	fail
	movq	%r14, %rdi
	movl	$0x2000, %esi
	movl	$1, %edx
	movl	$10, %eax
	syscall
	cmpq	$-12, %rax
	jne	fail
	movl	$5, %r13d
	lock addq	$1, (%r14)
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
fail:	movq	%r13, %rdi
	movl	$60, %eax
	syscall
