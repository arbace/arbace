# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): read(fd, _start, -_start), a length
# whose end wraps to 0: held off the code by name (Linux: EFAULT, 14)
# exit: 14
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$256, %rsp
	movl	$2, %eax
	leaq	name(%rip), %rdi
	xorl	%esi, %esi
	syscall
	movq	%rax, %rdi
	xorl	%eax, %eax
	leaq	_start(%rip), %rsi
	movq	%rsi, %rdx
	negq	%rdx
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
