# amd64 on the flat dialect (doc/core/SPEC.md §44.14): a function between the two is left with a value on the x87 stack, which longjmp does not restore: at
# the landing the top would be another register than what follows was lowered for. longjmp's jump traps by name (the processor goes on, one register deeper)
# exit: 4
	.text
	.globl	_start
	.type	_start,@function
_start:	fld1
	fstps	one(%rip)
	leaq	buf(%rip), %rdi
	call	setjmp
	incl	times(%rip)
	cmpl	$1, times(%rip)
	jne	2f
	call	mid
	ud2
2:	fldpi
	fadds	one(%rip)
	fistps	sum(%rip)
	movzwl	sum(%rip), %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start

	.type	mid,@function
mid:	pushq	%rbx
	fldpi
	fadds	one(%rip)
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
sum:	.zero	4
one:	.zero	4
