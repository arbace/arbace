# amd64 on the flat dialect (doc/core/SPEC.md §46.6): ioctl TIOCGWINSZ, by which musl's stdout asks whether it is a terminal: under the judges it is none,
# and the answer is ENOTTY.
# exit: 25
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$16, %eax
	movl	$1, %edi
	movl	$0x5413, %esi
	leaq	-64(%rsp), %rdx
	syscall
	negl	%eax
	movl	%eax, %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
