# crs23-signals-1223 (doc/core/SPEC.md §44.10): amd64's own sigtwo (arm64's twin, written for x86-64's struct: the handler, the flags, the
# restorer at 16, which SA_RESTORER requires, the mask at 24). SIGUSR1 and SIGUSR2 pending together (both blocked, both sent, then both
# unblocked by one rt_sigprocmask): Linux sets up SIGUSR1's frame, then SIGUSR2's on it, so SIGUSR2's handler runs first, with SIGUSR1 blocked
# while it runs, and SIGUSR1's after; at the end the mask is the program's again, empty. Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:	movq	$1, %r14
	leaq	act(%rip), %rsi
	leaq	handler(%rip), %rax
	movq	%rax, (%rsi)
	movq	$0x4000000, 8(%rsi)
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
	leaq	act(%rip), %rsi
	movq	$12, %rdi
	xorl	%edx, %edx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	testq	%rax, %rax
	jne	fail
	movq	$2, %r14
	movq	$0xa00, set(%rip)
	xorl	%edi, %edi
	leaq	set(%rip), %rsi
	xorl	%edx, %edx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	movq	$39, %rax
	syscall
	movq	%rax, %r15
	movq	%r15, %rdi
	movq	$10, %rsi
	movq	$62, %rax
	syscall
	movq	%r15, %rdi
	movq	$12, %rsi
	movq	$62, %rax
	syscall
	movq	$1, %rdi
	leaq	set(%rip), %rsi
	xorl	%edx, %edx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	movq	$3, %r14
	leaq	log(%rip), %rbx
	cmpb	$12, (%rbx)
	jne	fail
	movq	$4, %r14
	cmpb	$10, 1(%rbx)
	jne	fail
	movq	$5, %r14
	testq	$0x200, 8(%rbx)
	je	fail
	movq	$6, %r14
	xorl	%edi, %edi
	xorl	%esi, %esi
	leaq	cur(%rip), %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	cmpq	$0, cur(%rip)
	jne	fail
	xorl	%edi, %edi
	movq	$60, %rax
	syscall
fail:	movq	%r14, %rdi
	movq	$60, %rax
	syscall

handler:
	movq	%rdi, %r12
	leaq	log(%rip), %r8
	movq	16(%r8), %r9
	movb	%r12b, (%r8,%r9)
	addq	$1, %r9
	movq	%r9, 16(%r8)
	cmpq	$12, %r12
	jne	1f
	xorl	%edi, %edi
	xorl	%esi, %esi
	leaq	8(%r8), %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
1:	ret

restorer:
	movq	$15, %rax
	syscall

	.data
	.p2align 3
act:	.zero	32
set:	.zero	8
log:	.zero	24
cur:	.zero	8
