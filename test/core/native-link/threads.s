# Our own writing: the thread pointer set, and a thread-local object beside those of threads.c.
	.text
	.globl	threads
	.type	threads, @function
threads:
	movq	%rdi, %rsi
	movl	$0x1002, %edi
	movl	$158, %eax
	syscall
	ret
	.size	threads, .-threads
	.section	.tdata,"awT",@progbits
	.globl	other
	.type	other, @object
	.balign	4
other:	.long	21
	.size	other, 4
