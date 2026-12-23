# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): fcntl(fd, 0x100000005, a struct
# flock in the code): Linux and crt take the command's 32 bits, F_GETLK; held off the code by name (Linux: EFAULT, 14)
# exit: 14
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$256, %rsp
	movl	$2, %eax
	leaq	nm(%rip), %rdi
	xorl	%esi, %esi
	syscall
	movq	%rax, %rdi
	movl	$72, %eax
	movabsq	$0x100000005, %rsi
	leaq	_start(%rip), %rdx
	syscall
	movq	%rax, %rdi
	negq	%rdi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
	.p2align 3
nm:	.asciz	"/proc/self/exe"
