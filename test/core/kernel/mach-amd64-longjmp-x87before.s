# amd64 on the flat dialect (doc/core/SPEC.md §44.14): setjmp called with a number on the x87 stack, taken off before the jump: at the landing the text takes it to
# be there still, and the processor finds the register empty (a NaN, 0x80000000, whose low half is 0). A trap by name (a reading's l15, 12-23)
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	fld1
	fsts	one(%rip)
	leaq	buf(%rip), %rdi
	call	setjmp
	incl	times(%rip)
	cmpl	$1, times(%rip)
	jne	2f
	fstp	%st(0)
	call	mid
	ud2
2:	fadds	one(%rip)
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
	fstps	sum(%rip)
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
