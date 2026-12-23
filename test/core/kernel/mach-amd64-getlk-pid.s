# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): F_GETLK with no lock in the way
# writes l_type alone (F_UNLCK): l_pid, over x87's environment's bytes with no value, has none still, and its read traps
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$256, %rsp
	movl	$2, %eax
	leaq	name(%rip), %rdi
	xorl	%esi, %esi
	syscall
	movq	%rax, %rbx
	fnstenv	(%rsp)
	leaq	-8(%rsp), %rdx
	movq	$0, -8(%rsp)
	movq	$0, (%rsp)
	movq	$0, 8(%rsp)
	movl	$72, %eax
	movq	%rbx, %rdi
	movl	$5, %esi
	syscall
	testq	%rax, %rax
	jne	1f
	movl	16(%rsp), %ecx
	xorl	%edi, %edi
	testl	%ecx, %ecx
	jne	2f
	nop
	jmp	2f
1:	movl	$9, %edi
2:
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
	.data
	.p2align 3
iov:	.quad	0, 5, 0, 3
name:	.asciz	"/proc/self/exe"
