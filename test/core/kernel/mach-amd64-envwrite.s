# amd64 on the flat dialect (doc/core/SPEC.md §46.9): x87's environment, whose last 16 bytes have no value here, given to write: a trap, never the bytes that stood there.
# The processor writes 28 bytes.
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$32, %rsp
	fnstenv	(%rsp)
	movl	$1, %edi
	movq	%rsp, %rsi
	movl	$28, %edx
	movl	$1, %eax
	syscall
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
