# CRS23 row 12 (doc/core/SPEC.md §44.6): mprotect takes PROT_EXEC from the page of the code that runs: Linux ends with 139 at the next instruction
# exit: 139
	.text
	.globl	_start
_start:	movl	$1, %r13d
	leaq	_start(%rip), %rdi
	andq	$-4096, %rdi
	movl	$0x1000, %esi
	movl	$1, %edx
	movl	$10, %eax
	syscall
	testq	%rax, %rax
	jnz	fail
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
fail:	movq	%r13, %rdi
	movl	$60, %eax
	syscall
