# amd64 on the flat dialect (doc/core/SPEC.md §46.8): r11 has a value on one of two ways only, and is stored where they meet: refused.
# exit: 0
	.text
	.globl	_start
_start:
	movl	$39, %eax
	syscall
	testl	%eax, %eax
	je	1f
	movl	$5, %r11d
1:	movl	%r11d, -8(%rsp)
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
