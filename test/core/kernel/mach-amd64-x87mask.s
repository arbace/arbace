# amd64 on the flat dialect (doc/core/SPEC.md §46.4): a division by zero that the control word does not mask, and the wait at which the processor stops.
	.text
	.globl	_start
_start:
	pushq	$0x37b
	fldcw	(%rsp)
	fld1
	fldz
	fdivrp
	fwait
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
