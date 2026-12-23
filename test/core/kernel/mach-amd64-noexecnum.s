# CRS23 row 12 (doc/core/SPEC.md §44.6): mach-amd64-noexec.s by a number that memory holds: Linux ends with 139
# exit: 139
	.text
	.globl	_start
_start:	movl	$1, %r13d
	leaq	_start(%rip), %rdi
	andq	$-4096, %rdi
	movl	$0x1000, %esi
	movl	$1, %edx
	movq	number(%rip), %rax
	syscall
	testq	%rax, %rax
	jnz	fail
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
fail:	movq	%r13, %rdi
	movl	$60, %eax
	syscall
	.data
	.p2align	3
number:	.quad	10
