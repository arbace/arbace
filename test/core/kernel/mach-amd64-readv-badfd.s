# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): readv of a descriptor that is none,
# its iovec at 0: Linux answers EBADF (9)
# exit: 9
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$256, %rsp
	movl	$19, %eax
	movl	$77, %edi
	xorl	%esi, %esi
	movl	$1, %edx
	syscall
	movq	%rax, %rdi
	negq	%rdi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
