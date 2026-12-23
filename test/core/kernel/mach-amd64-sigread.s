# crs23-signals-1223 (doc/core/SPEC.md §44.10): a handler of SIGUSR1 (SA_SIGINFO, SA_RESTORER) that kill sends the program itself reads one
# register and the pc through its ucontext (musl's gregs at 40: rbx at 128, rip at 168): rbx as the program set it, the address after the
# syscall; rdi, rsi and rdx the signal, its siginfo (si_signo 10) and the ucontext 304 bytes below it. The exit status 0, or the number of the
# failing step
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
	movabsq	$0x123400005a5a, %rbx
	movq	$10, %rsi
	movq	$62, %rax
	syscall
after:	testq	%rax, %rax
	jne	fail
	leaq	seen(%rip), %r8
	movq	$3, %r14
	cmpq	%rbx, (%r8)
	jne	fail
	movq	$4, %r14
	leaq	after(%rip), %rcx
	cmpq	%rcx, 8(%r8)
	jne	fail
	movq	$5, %r14
	cmpq	$1, 16(%r8)
	jne	fail
	xorl	%edi, %edi
	movq	$60, %rax
	syscall
fail:	movq	%r14, %rdi
	movq	$60, %rax
	syscall

handler:
	leaq	seen(%rip), %r8
	movq	128(%rdx), %rax
	movq	%rax, (%r8)
	movq	168(%rdx), %rax
	movq	%rax, 8(%r8)
	# the arguments: the signal, si_signo, the ucontext 304 bytes below the siginfo
	xorl	%ecx, %ecx
	cmpq	$10, %rdi
	jne	1f
	cmpl	$10, (%rsi)
	jne	1f
	leaq	304(%rdx), %rax
	cmpq	%rax, %rsi
	jne	1f
	movq	$1, %rcx
1:	movq	%rcx, 16(%r8)
	ret

restorer:
	movq	$15, %rax
	syscall

	.data
	.p2align 3
act:	.zero	32
seen:	.zero	24
