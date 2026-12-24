# crs23-signals-1223 (doc/core/SPEC.md §44.10): amd64's own sigdefer (arm64's twin, written for x86-64's struct: the handler, the flags, the
# restorer at 16, which SA_RESTORER requires, the mask at 24). SIGUSR1's handler sends SIGUSR1 again at its first run. Without SA_NODEFER the
# second is held until rt_sigreturn: two runs, never nested (deepest 1); with SA_NODEFER it runs inside the first (deepest 2). Exit 0, or the
# failing step
# exit: 0
	.text
	.globl	_start
_start:	movq	$1, %r14
	movq	$0x4000000, %r15
	call	install
	testq	%rax, %rax
	jne	fail
	call	fire
	movq	$2, %r14
	leaq	runs(%rip), %rbx
	cmpq	$2, (%rbx)
	jne	fail
	movq	$3, %r14
	cmpq	$1, 16(%rbx)
	jne	fail
	movq	$4, %r14
	movq	$0, (%rbx)
	movq	$0, 8(%rbx)
	movq	$0, 16(%rbx)
	movq	$0x44000000, %r15
	call	install
	testq	%rax, %rax
	jne	fail
	call	fire
	movq	$5, %r14
	leaq	runs(%rip), %rbx
	cmpq	$2, (%rbx)
	jne	fail
	movq	$6, %r14
	cmpq	$2, 16(%rbx)
	jne	fail
	xorl	%edi, %edi
	movq	$60, %rax
	syscall
fail:	movq	%r14, %rdi
	movq	$60, %rax
	syscall

install:
	leaq	act(%rip), %rsi
	leaq	handler(%rip), %rax
	movq	%rax, (%rsi)
	movq	%r15, 8(%rsi)
	leaq	restorer(%rip), %rax
	movq	%rax, 16(%rsi)
	movq	$0, 24(%rsi)
	movq	$10, %rdi
	xorl	%edx, %edx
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

handler:
	leaq	runs(%rip), %r8
	movq	(%r8), %r9
	addq	$1, %r9
	movq	%r9, (%r8)
	movq	8(%r8), %r10
	addq	$1, %r10
	movq	%r10, 8(%r8)
	cmpq	16(%r8), %r10
	jle	1f
	movq	%r10, 16(%r8)
1:	cmpq	$1, %r9
	jne	2f
	movq	$39, %rax
	syscall
	movq	%rax, %rdi
	movq	$10, %rsi
	movq	$62, %rax
	syscall
	leaq	runs(%rip), %r8
2:	subq	$1, 8(%r8)
	ret

restorer:
	movq	$15, %rax
	syscall

	.data
	.p2align 3
act:	.zero	32
runs:	.zero	24
