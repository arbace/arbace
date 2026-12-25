# asm-large-1225 (doc/core/SPEC.md §46.10): a mapping of 1 GiB, never touched, given back: both succeed, as on Linux (its overcommit takes 1 GiB untouched)
# exit: 7
	.text
	.globl	_start
_start:	movl	$9, %eax
	xorl	%edi, %edi
	movl	$0x40000000, %esi
	movl	$3, %edx
	movl	$0x22, %r10d
	movq	$-1, %r8
	xorl	%r9d, %r9d
	syscall
	testq	%rax, %rax
	js	1f
	movq	%rax, %rdi
	movl	$0x40000000, %esi
	movl	$11, %eax
	syscall
	testq	%rax, %rax
	jnz	1f
	movl	$60, %eax
	movl	$7, %edi
	syscall
1:	movl	$60, %eax
	movl	$1, %edi
	syscall
