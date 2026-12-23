# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): readv whose first buffer is its own
# iovecs: Linux takes them all before it reads (40 bytes, the second buffer's 8 among them, exit 0); crt takes them one at a time, so the
# judge refuses it by name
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
	leaq	iov(%rip), %rsi
	movq	%rsi, (%rsi)
	movq	$32, 8(%rsi)
	leaq	16(%rsp), %rax
	movq	%rax, 16(%rsi)
	movq	$8, 24(%rsi)
	movl	$19, %eax
	movq	%rbx, %rdi
	movl	$2, %edx
	syscall
	cmpq	$40, %rax
	jne	1f
	movq	16(%rsp), %rax
	xorl	%edi, %edi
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
