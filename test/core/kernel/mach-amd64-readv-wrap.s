# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): readv with an iovec over the code
# whose length wraps: held by name (Linux: EINVAL, 22)
# exit: 22
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$256, %rsp
	movl	$2, %eax
	leaq	name(%rip), %rdi
	xorl	%esi, %esi
	syscall
	movq	%rax, %rdi
	leaq	_start(%rip), %rax
	leaq	iov(%rip), %rsi
	movq	%rax, (%rsi)
	negq	%rax
	movq	%rax, 8(%rsi)
	movl	$19, %eax
	movl	$1, %edx
	syscall
	movq	%rax, %rdi
	negq	%rdi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
	.data
	.p2align 3
iov:	.quad	0, 5, 0, 3
name:	.asciz	"/proc/self/exe"
