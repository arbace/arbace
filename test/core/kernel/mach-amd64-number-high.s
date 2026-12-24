# mach-silent-1224 (doc/core/SPEC.md §46.6): Linux takes a system call's number from the low 32 bits of RAX (do_syscall_64's `int nr`), and a
# signal's, an int, from EDI: what stands above is not looked at. Exit 0, or the failing step: 1 getpid by 0x100000027 gives another answer, 2
# rt_sigaction of 0x10000000a is refused, 3 the action it set is not SIGUSR1's
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$64, %rsp
	movl	$39, %eax
	syscall
	movq	%rax, %rbx
	movabsq	$0x100000027, %rax
	syscall
	movl	$1, %edi
	cmpq	%rax, %rbx
	jne	out
	movq	$1, (%rsp)
	movq	$0, 8(%rsp)
	movq	$0, 16(%rsp)
	movq	$0, 24(%rsp)
	movabsq	$0x10000000a, %rdi
	movq	%rsp, %rsi
	xorl	%edx, %edx
	movl	$8, %r10d
	movl	$13, %eax
	syscall
	movl	$2, %edi
	testq	%rax, %rax
	jne	out
	movl	$10, %edi
	xorl	%esi, %esi
	leaq	32(%rsp), %rdx
	movl	$8, %r10d
	movl	$13, %eax
	syscall
	movl	$3, %edi
	cmpq	$1, 32(%rsp)
	jne	out
	xorl	%edi, %edi
out:	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
