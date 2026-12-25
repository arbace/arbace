# asm-large-1225 (doc/core/SPEC.md §46.10): the break moved 200 MiB past where it starts (past 128 MiB; Linux's RLIMIT_DATA unlimited): the new break is
# the one asked for, and its first and last bytes hold what is stored there, 9 and 9
# exit: 18
	.text
	.globl	_start
_start:	movl	$12, %eax
	xorl	%edi, %edi
	syscall
	movq	%rax, %rbx
	leaq	0xc800000(%rbx), %r12
	movq	%r12, %rdi
	movl	$12, %eax
	syscall
	cmpq	%r12, %rax
	jne	1f
	movb	$9, -1(%r12)
	movb	$9, (%rbx)
	movzbl	-1(%r12), %edi
	movzbl	(%rbx), %eax
	addl	%eax, %edi
	movl	$60, %eax
	syscall
1:	movl	$60, %eax
	movl	$1, %edi
	syscall
