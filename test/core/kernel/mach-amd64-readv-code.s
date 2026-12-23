# amd64 on the flat dialect (doc/core/SPEC.md §44.6; CRS23 mach-real-amd64, mach-real-riscv64-1223's hold): readv whose second buffer is
# the program's own code, which Linux answers with EFAULT (the text is not writable) and the judge refuses by name: the lowered code
# would not see it changed.
# exit: 14
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$2, %eax
	leaq	name(%rip), %rdi
	xorl	%esi, %esi
	syscall
	movq	%rax, %rdi
	leaq	_start(%rip), %rax
	movq	%rax, iov+16(%rip)
	movl	$19, %eax
	leaq	iov(%rip), %rsi
	movl	$2, %edx
	syscall
	movq	%rax, %rdi
	negq	%rdi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start

	.data
name:	.asciz	"/proc/self/exe"
	.p2align 3
iov:	.quad	buf, 4, 0, 4
	.bss
buf:	.zero	8
