# crs23-signals-1223 (doc/core/SPEC.md §44.10): amd64's own sigmask (arm64's twin, written for x86-64's frame): a handler (SA_SIGINFO) that
# adds SIGUSR2 to its ucontext's uc_sigmask (the ucontext's 296): after rt_sigreturn the program's mask holds SIGUSR2 (bit 11), as
# rt_sigprocmask tells. Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:	movq	$1, %r14
	leaq	act(%rip), %rsi
	leaq	handler(%rip), %rax
	movq	%rax, (%rsi)
	movq	$0x4000004, 8(%rsi)
	leaq	restorer(%rip), %rax
	movq	%rax, 16(%rsi)
	movq	$0, 24(%rsi)
	movq	$10, %rdi
	xorl	%edx, %edx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	testq	%rax, %rax
	jne	fail
	movq	$2, %r14
	movq	$39, %rax
	syscall
	movq	%rax, %rdi
	movq	$10, %rsi
	movq	$62, %rax
	syscall
	testq	%rax, %rax
	jne	fail
	movq	$3, %r14
	xorl	%edi, %edi
	xorl	%esi, %esi
	leaq	cur(%rip), %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	testq	%rax, %rax
	jne	fail
	movq	$4, %r14
	cmpq	$0x800, cur(%rip)
	jne	fail
	xorl	%edi, %edi
	movq	$60, %rax
	syscall
fail:	movq	%r14, %rdi
	movq	$60, %rax
	syscall

handler:
	orq	$0x800, 296(%rdx)
	ret

restorer:
	movq	$15, %rax
	syscall

	.data
	.p2align 3
act:	.zero	32
cur:	.zero	8
