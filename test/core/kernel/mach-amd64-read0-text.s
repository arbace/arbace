# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): read of 0 bytes into the code
# meets nothing: Linux answers 0
# exit: 0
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
	leaq	1f(%rip), %rsi
	xorl	%edx, %edx
	syscall
1:	movq	%rax, %rdi
	negq	%rdi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
	.data
	.p2align 3
iov:	.quad	0, 5, 0, 3
name:	.asciz	"/proc/self/exe"
