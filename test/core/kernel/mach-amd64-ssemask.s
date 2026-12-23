# amd64 on the flat dialect (doc/core/SPEC.md §46.9): a division by zero that MXCSR does not mask, where the processor stops.
	.text
	.globl	_start
_start:
	pushq	$0x1d80
	ldmxcsr	(%rsp)
	movl	$1, %eax
	cvtsi2sdl	%eax, %xmm0
	xorps	%xmm1, %xmm1
	divsd	%xmm1, %xmm0
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
