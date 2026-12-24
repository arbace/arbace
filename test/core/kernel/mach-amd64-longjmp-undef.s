# amd64 on the flat dialect (doc/core/SPEC.md §44.14): what holds after setjmp is what holds on both ways there. r11 has a value when setjmp comes back first; a system call
# leaves it none before longjmp comes back there: the lowering refuses the read by name (the processor: its flags).
# exit: 70
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$1, %r11d
	leaq	buf(%rip), %rdi
	call	setjmp
	testl	%eax, %eax
	jne	2f
	movl	$39, %eax
	syscall
	leaq	buf(%rip), %rdi
	movl	$1, %esi
	call	longjmp
	ud2
2:	movl	%r11d, %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start

	.type	setjmp,@function
setjmp:	movq	%rbx, (%rdi)
	leaq	8(%rsp), %rdx
	movq	%rdx, 48(%rdi)
	movq	(%rsp), %rdx
	movq	%rdx, 56(%rdi)
	xorl	%eax, %eax
	ret
	.size	setjmp, .-setjmp

	.type	longjmp,@function
longjmp:
	movl	%esi, %eax
	movq	(%rdi), %rbx
	movq	48(%rdi), %rsp
	jmpq	*56(%rdi)
	.size	longjmp, .-longjmp

	.bss
	.p2align 3
buf:	.zero	64
