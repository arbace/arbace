# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): arch_prctl(ARCH_GET_FS) over bytes
# with no value (x87's environment): the store gives them one, and they are read
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$256, %rsp
	fnstenv	(%rsp)
	movl	$158, %eax
	movl	$0x1003, %edi
	leaq	16(%rsp), %rsi
	syscall
	movq	16(%rsp), %rdi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
