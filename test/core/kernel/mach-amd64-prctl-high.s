# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): ARCH_SET_FS of an address past
# the user's (TASK_SIZE_MAX): Linux answers EPERM, 1
# exit: 1
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$256, %rsp
	movl	$158, %eax
	movl	$0x1002, %edi
	movq	$-4096, %rsi
	syscall
	movq	%rax, %rdi
	negq	%rdi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
