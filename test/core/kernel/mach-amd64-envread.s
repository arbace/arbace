# amd64 on the flat dialect (doc/core/SPEC.md §46.8): the address of x87's last instruction, which fnstenv stores and the table gives no value, read back. Memory held
# another number there before, so a run that does not see it ends with 1; it traps. The processor has the address of the fld1.
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$64, %rsp
	movl	$7, 12(%rsp)
last:	fld1
	fnstenv	(%rsp)
	movl	$1, %edi
	cmpl	$7, 12(%rsp)
	je	1f
	xorl	%edi, %edi
1:	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
