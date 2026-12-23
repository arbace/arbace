# crs23-signals-1223 (doc/core/SPEC.md §44.10): amd64's own siglater (arm64's twin): as sigheld, but SIGUSR1's handler reads its uc_sigmask
# (Linux: the mask before, 0) and changes nothing; SIGUSR2's handler runs after its rt_sigreturn. Exit 0, or the failing step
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
	movq	$0x800, 24(%rsi)
	movq	$10, %rdi
	xorl	%edx, %edx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	testq	%rax, %rax
	jne	fail
	leaq	act(%rip), %rsi
	movq	$0, 24(%rsi)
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
	cmpb	$10, (%rbx)
	jne	fail
	movq	$4, %r14
	cmpb	$12, 1(%rbx)
	jne	fail
	movq	$5, %r14
	cmpq	$0, seen(%rip)
	jne	fail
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
	cmpq	$10, %r12
	jne	1f
	movq	296(%rdx), %rax
	movq	%rax, seen(%rip)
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
seen:	.zero	8
