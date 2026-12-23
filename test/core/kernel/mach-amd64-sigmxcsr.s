# crs23-signals-1223 (doc/core/SPEC.md §44.10): amd64's twin of arm64's sigfpcr: a handler (SA_SIGINFO) that sets MXCSR's RC to toward zero
# (bits 13-14) in its FXSAVE area (the ucontext's fpregs pointer at 224, MXCSR at its 24): Linux gives the program that MXCSR after rt_sigreturn.
# 1.5 converted by cvtsd2si is then 1, not 2. No cell holds MXCSR, so the flat run traps by its name (mach$deliver). On this processor: exit 0,
# or the step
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
	cmpq	$1, %rax
	jne	fail
	xorl	%edi, %edi
	movq	$60, %rax
	syscall
fail:	movq	%r14, %rdi
	movq	$60, %rax
	syscall

handler:
	movq	224(%rdx), %rax
	orl	$0x6000, 24(%rax)
	ret

restorer:
	movq	$15, %rax
	syscall

	.data
	.p2align 3
act:	.zero	32
half:	.quad	0x3ff8000000000000
