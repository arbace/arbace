# amd64 on the flat dialect (doc/core/SPEC.md §44.10, §46.9): a handler that reads r11 in its context (at 64), where the call left its flags, of
# which this machine has no value: a trap by name. On this processor they are not 0: exit 0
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
	movq	$3, %r14
	cmpq	$0, seen(%rip)
	je	fail
	xorl	%edi, %edi
	movq	$60, %rax
	syscall
fail:	movq	%r14, %rdi
	movq	$60, %rax
	syscall

handler:
	movq	64(%rdx), %rax
	movq	%rax, seen(%rip)
	ret

restorer:
	movq	$15, %rax
	syscall

	.data
	.p2align 3
act:	.zero	32
seen:	.quad	0
