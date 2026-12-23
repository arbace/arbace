# amd64 on the flat dialect (doc/core/SPEC.md §46.9): MXCSR's bit that makes a denormal result zero, which the processor takes. The table has no meaning for it, and
# the program traps.
# exit: 0
	.text
	.globl	_start
_start:
	pushq	$0x9f80
	ldmxcsr	(%rsp)
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
