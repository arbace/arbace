# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): a page whose bytes have no value
# (x87's environment at 0) mapped again with a length of 1 (MAP_FIXED): the whole page is new, zeros, and 16 has a value
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$256, %rsp
	movl	$9, %eax
	xorl	%edi, %edi
	movl	$4096, %esi
	movl	$3, %edx
	movl	$0x22, %r10d
	movq	$-1, %r8
	xorl	%r9d, %r9d
	syscall
	movq	%rax, %rbx
	fnstenv	(%rbx)
	movl	$9, %eax
	movq	%rbx, %rdi
	movl	$1, %esi
	movl	$3, %edx
	movl	$0x32, %r10d
	movq	$-1, %r8
	xorl	%r9d, %r9d
	syscall
	movq	16(%rbx), %rdi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
