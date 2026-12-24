# c-silent-2-1223 (doc/core/SPEC.md §44.10): the action of a signal is its own when its frame is set up. SIGUSR1 (SA_RESETHAND) and SIGUSR2
# pending together: Linux sets up both frames before a handler runs, so in SIGUSR2's, which runs first, SIGUSR1's action is SIG_DFL already, and
# the other handler it gives SIGUSR1 there is not the one that runs: the frame set up has the first. Exit 0, or the failing step. Linux 7.3.9: 0
# exit: 0
	.text
	.globl	_start
_start:	movq	$1, %r14
	leaq	act(%rip), %rsi
	leaq	handler(%rip), %rax
	movq	%rax, (%rsi)
	movl	$0x84000000, %eax
	movq	%rax, 8(%rsi)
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
	movq	$0x4000000, 8(%rsi)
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
	cmpb	$1, 24(%rbx)
	je	fail
	movq	$6, %r14
	cmpq	$0, old(%rip)
	jne	fail
	movq	$7, %r14
	movq	$10, %rdi
	xorl	%esi, %esi
	leaq	old(%rip), %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	leaq	other(%rip), %rax
	cmpq	%rax, old(%rip)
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
	leaq	act(%rip), %rsi
	leaq	other(%rip), %rax
	movq	%rax, (%rsi)
	movq	$10, %rdi
	leaq	old(%rip), %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
1:	ret

other:	leaq	log(%rip), %r8
	movb	$1, 24(%r8)
	ret

restorer:
	movq	$15, %rax
	syscall

	.data
	.p2align 3
act:	.zero	32
set:	.zero	8
log:	.zero	32
old:	.zero	32
