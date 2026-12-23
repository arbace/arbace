# crs23-signals-1223 (doc/core/SPEC.md §44.10): a handler of SIGUSR1 that kill sends the program itself changes two registers in its ucontext
# (musl's gregs at 40: r12 at 72, rax at 144), rax, the result of kill, to 77 and r12 to 99; rt_sigreturn, by the restorer, gives the program
# both. r13, which the handler changes itself and not in the context, is the program's again. The exit status 0, or the number of the failing step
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
	movq	$5, %r12
	movq	$6, %r13
	movq	$10, %rsi
	movq	$62, %rax
	syscall
	cmpq	$77, %rax
	jne	fail
	movq	$3, %r14
	cmpq	$99, %r12
	jne	fail
	movq	$4, %r14
	cmpq	$6, %r13
	jne	fail
	xorl	%edi, %edi
	movq	$60, %rax
	syscall
fail:	movq	%r14, %rdi
	movq	$60, %rax
	syscall

handler:
	movq	$77, 144(%rdx)
	movq	$99, 72(%rdx)
	movq	$55, %r13
	ret

restorer:
	movq	$15, %rax
	syscall

	.data
	.p2align 3
act:	.zero	32
