# amd64 on the flat dialect (doc/core/SPEC.md §46.9): the stack where bytes with no value stood, used again. A function stores x87's environment in its own part of the
# stack and returns; the next writes one byte there and reads the eight about it, as strlen does. Then the same below a signal's frame. Then rt_sigprocmask and rt_sigaction write
# over such bytes. The status names the step.
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$1, %r14d
	call	env
	call	word
	cmpl	$65, %eax
	jne	bad
	movl	$2, %r14d
	leaq	act(%rip), %rsi
	leaq	handler(%rip), %rax
	movq	%rax, (%rsi)
	movq	$0x4000004, 8(%rsi)
	leaq	restorer(%rip), %rax
	movq	%rax, 16(%rsi)
	movl	$10, %edi
	xorl	%edx, %edx
	movl	$8, %r10d
	movl	$13, %eax
	syscall
	testq	%rax, %rax
	jne	bad
	movl	$39, %eax
	syscall
	movl	%eax, %edi
	movl	$10, %esi
	movl	$62, %eax
	syscall
	movl	$3, %r14d
	# every eight bytes of what was the frame
	leaq	-1024(%rsp), %rsi
1:	movb	$65, (%rsi)
	movq	(%rsi), %rax
	cmpb	$65, %al
	jne	bad
	addq	$8, %rsi
	cmpq	%rsp, %rsi
	jb	1b
	movl	$4, %r14d
	subq	$64, %rsp
	fnstenv	(%rsp)
	xorl	%edi, %edi
	xorl	%esi, %esi
	leaq	16(%rsp), %rdx
	movl	$8, %r10d
	movl	$14, %eax
	syscall
	cmpq	$0, 16(%rsp)
	jne	bad
	movl	$5, %r14d
	fnstenv	(%rsp)
	movl	$10, %edi
	xorl	%esi, %esi
	leaq	16(%rsp), %rdx
	movl	$8, %r10d
	movl	$13, %eax
	syscall
	leaq	handler(%rip), %rax
	cmpq	%rax, 16(%rsp)
	jne	bad
	xorl	%r14d, %r14d
bad:	movl	%r14d, %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start

	.type	env,@function
env:	subq	$64, %rsp
	fnstenv	(%rsp)
	movzwl	(%rsp), %eax
	addq	$64, %rsp
	ret
	.size	env, .-env

	.type	word,@function
word:	subq	$64, %rsp
	movb	$65, 16(%rsp)
	movq	16(%rsp), %rax
	movzbl	%al, %eax
	addq	$64, %rsp
	ret
	.size	word, .-word

	.type	handler,@function
handler:
	ret
	.size	handler, .-handler

restorer:
	movq	$15, %rax
	syscall

	.data
	.p2align 3
act:	.zero	32
