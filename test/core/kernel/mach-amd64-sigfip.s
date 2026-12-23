# amd64 on the flat dialect (doc/core/SPEC.md §44.10, §46.9): a handler that reads the address of x87's last instruction in its context (fpregs at 8), which this machine
# does not hold: a trap by name. On this processor: exit 0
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
	movsd	half(%rip), %xmm0
	cvtsd2si	%xmm0, %rax
	cmpq	$2, %rax
	jne	fail
	xorl	%edi, %edi
	movq	$60, %rax
	syscall
fail:	movq	%r14, %rdi
	movq	$60, %rax
	syscall

handler:
	movq	224(%rdx), %rax
	movq	8(%rax), %rcx
	ret

restorer:
	movq	$15, %rax
	syscall

	.data
	.p2align 3
act:	.zero	32
half:	.quad	0x3ff8000000000000
