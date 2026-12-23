# CRS23 row 12 (doc/core/SPEC.md §44.6): code made while the program runs: a ret written into a page, mprotect makes it executable, a call to it; Linux returns and ends with 0
# exit: 0
	.text
	.globl	_start
_start:	movl	$1, %r13d
	xorl	%edi, %edi
	movl	$0x1000, %esi
	movl	$3, %edx
	movl	$0x22, %r10d
	movq	$-1, %r8
	xorl	%r9d, %r9d
	movl	$9, %eax
	syscall
	movq	%rax, %r12
	movb	$0xc3, (%r12)		# ret
	movq	%r12, %rdi
	movl	$0x1000, %esi
	movl	$5, %edx
	movl	$10, %eax
	syscall
	testq	%rax, %rax
	jnz	fail
	callq	*%r12
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
fail:	movq	%r13, %rdi
	movl	$60, %eax
	syscall
