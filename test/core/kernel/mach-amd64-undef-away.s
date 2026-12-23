# amd64 on the flat dialect (doc/core/SPEC.md §46.7): a function goes on as another by a conditional jump, and that one stores r11, which has had no defined value
# since the system call: refused, as by a jump or a call.
# exit: 0
	.text
	.globl	_start
_start:
	movl	$39, %eax
	syscall
	testl	%eax, %eax
	jne	keep
	movl	$60, %eax
	syscall
	.type	keep, @function
keep:	movl	%r11d, -8(%rsp)
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
	.size	keep, .-keep
