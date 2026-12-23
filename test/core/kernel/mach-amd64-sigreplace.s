# crs23-signals-1223 (doc/core/SPEC.md §44.10): amd64's own sigreplace (arm64's twin, written for x86-64's struct: the handler, the flags, the
# restorer at 16, the mask at 24). One function installs hand1 (SA_RESTORER and SA_SIGINFO, mask SIGUSR2), another installs hand2 and gets the
# old action back: hand1, its flags, its restorer, its mask; a kill runs hand2; the old action installed again from what came back, a kill runs
# hand1. Then hand1 with SA_RESETHAND: a kill runs it, and the action asked after is SIG_DFL with sa_flags as they were (kernel/signal.c's
# get_signal sets only sa_handler). Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:	movq	$1, %r14
	call	one
	testq	%rax, %rax
	jne	fail
	movq	$2, %r14
	call	two
	testq	%rax, %rax
	jne	fail
	leaq	old(%rip), %rbx
	movq	$3, %r14
	leaq	hand1(%rip), %rax
	cmpq	%rax, (%rbx)
	jne	fail
	movq	$4, %r14
	cmpq	$0x4000004, 8(%rbx)
	jne	fail
	movq	$5, %r14
	leaq	restorer(%rip), %rax
	cmpq	%rax, 16(%rbx)
	jne	fail
	movq	$6, %r14
	cmpq	$0x800, 24(%rbx)
	jne	fail
	movq	$7, %r14
	call	fire
	cmpq	$2, mark(%rip)
	jne	fail
	movq	$8, %r14
	leaq	old(%rip), %rsi
	movq	$10, %rdi
	xorl	%edx, %edx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	testq	%rax, %rax
	jne	fail
	call	fire
	cmpq	$1, mark(%rip)
	jne	fail
	movq	$9, %r14
	leaq	act(%rip), %rsi
	movl	$0x84000004, %eax
	movq	%rax, 8(%rsi)
	movq	$10, %rdi
	xorl	%edx, %edx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	testq	%rax, %rax
	jne	fail
	movq	$0, mark(%rip)
	call	fire
	cmpq	$1, mark(%rip)
	jne	fail
	movq	$10, %r14
	leaq	old(%rip), %rdx
	movq	$10, %rdi
	xorl	%esi, %esi
	movq	$8, %r10
	movq	$13, %rax
	syscall
	testq	%rax, %rax
	jne	fail
	cmpq	$0, old(%rip)
	jne	fail
	movq	$11, %r14
	movl	$0x84000004, %eax
	cmpq	%rax, old+8(%rip)
	jne	fail
	xorl	%edi, %edi
	movq	$60, %rax
	syscall
fail:	movq	%r14, %rdi
	movq	$60, %rax
	syscall

one:
	leaq	act(%rip), %rsi
	leaq	hand1(%rip), %rax
	movq	%rax, (%rsi)
	movq	$0x4000004, 8(%rsi)
	leaq	restorer(%rip), %rax
	movq	%rax, 16(%rsi)
	movq	$0x800, 24(%rsi)
	movq	$10, %rdi
	xorl	%edx, %edx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	ret

two:
	leaq	act2(%rip), %rsi
	leaq	hand2(%rip), %rax
	movq	%rax, (%rsi)
	movq	$0x4000000, 8(%rsi)
	leaq	restorer(%rip), %rax
	movq	%rax, 16(%rsi)
	movq	$0, 24(%rsi)
	leaq	old(%rip), %rdx
	movq	$10, %rdi
	movq	$8, %r10
	movq	$13, %rax
	syscall
	ret

fire:
	movq	$39, %rax
	syscall
	movq	%rax, %rdi
	movq	$10, %rsi
	movq	$62, %rax
	syscall
	ret

hand1:	movq	$1, mark(%rip)
	ret

hand2:	movq	$2, mark(%rip)
	ret

restorer:
	movq	$15, %rax
	syscall

	.data
	.p2align 3
act:	.zero	32
act2:	.zero	32
old:	.zero	32
mark:	.zero	8
