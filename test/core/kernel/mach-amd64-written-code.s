# amd64 on the flat dialect (doc/core/SPEC.md §44.6, §46.9; CRS23 mach-real-amd64): clock_gettime whose timespec is the program's own code,
# which Linux answers with EFAULT (the text is not writable) and the judge refuses by name, held off by `written`'s entry as every call
# that writes is (main, 12-23: one table for what a call writes and what it may not).
# exit: 14
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$228, %eax
	xorl	%edi, %edi
	leaq	_start(%rip), %rsi
	syscall
	movq	%rax, %rdi
	negq	%rdi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
