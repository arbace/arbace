# amd64 on the flat dialect (doc/core/SPEC.md §44.10, §46.8): the flags of MXCSR and of x87's status word in a signal's context, in a program that reads neither itself:
# they are kept for the handler alone. After 1/3 in both units each says inexact (bit 5) and nothing else. Exit 0, or 1 for MXCSR's and 2 for x87's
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
	movsd	one(%rip), %xmm0
	divsd	three(%rip), %xmm0
	fld1
	fdivl	three(%rip)
	movq	$39, %rax
	syscall
	movq	%rax, %rdi
	movq	$10, %rsi
	movq	$62, %rax
	syscall
	movq	step(%rip), %r14
fail:	movq	%r14, %rdi
	movq	$60, %rax
	syscall

handler:
	movq	224(%rdx), %rax
	xorl	%ecx, %ecx
	movl	24(%rax), %esi
	andl	$0x3f, %esi
	cmpl	$0x20, %esi
	je	1f
	orl	$1, %ecx
1:	movzwl	2(%rax), %esi
	andl	$0x3f, %esi
	cmpl	$0x20, %esi
	je	2f
	orl	$2, %ecx
2:	movq	%rcx, step(%rip)
	ret

restorer:
	movq	$15, %rax
	syscall

	.data
	.p2align 3
act:	.zero	32
step:	.quad	99
one:	.quad	0x3ff0000000000000
three:	.quad	0x4008000000000000
