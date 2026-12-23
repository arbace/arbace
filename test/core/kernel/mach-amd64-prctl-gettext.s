# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): arch_prctl(ARCH_GET_FS) into the
# program's code: the judge's own store is `written`'s, held off the code by name (Linux: EFAULT, 14)
# exit: 14
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$256, %rsp
	movl	$158, %eax
	movl	$0x1003, %edi
	leaq	_start(%rip), %rsi
	syscall
	movq	%rax, %rdi
	negq	%rdi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
