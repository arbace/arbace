# amd64 on the flat dialect (doc/core/SPEC.md §46.6): r11 stored after a system call, which leaves the flags in it: no defined value here, so refused.
# exit: 0
	.text
	.globl	_start
_start:
	movl	$39, %eax
	syscall
	movq	%r11, -8(%rsp)
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
