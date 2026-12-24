# amd64 on the flat dialect (doc/core/SPEC.md §44.14): a function between setjmp's and longjmp's, left and never come back to. It changes rbx, which the buffer
# has (2 again after the landing, not its 5), and rcx, which the buffer does not (its 7 stays, not the 1 of before).
# exit: 47
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$2, %ebx
	movl	$1, %ecx
	leaq	buf(%rip), %rdi
	call	setjmp
	incl	times(%rip)
	cmpl	$1, times(%rip)
	jne	2f
	call	mid
	ud2
2:	leal	(%rcx,%rax,8), %edi
	shll	$4, %ebx
	addl	%ebx, %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start

	.type	mid,@function
mid:	pushq	%rbx
	movl	$5, %ebx
	movabsq	$0x8000000000000000, %rdx	# the walk that looks for the shape takes it from a number: its negative is itself
	cmpq	%rdx, %rbx
	movl	$7, %ecx
	leaq	buf(%rip), %rdi
	movl	$1, %esi
	call	longjmp
	popq	%rbx
	ret
	.size	mid, .-mid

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
times:	.zero	4
