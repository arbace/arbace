# amd64 on the flat dialect (doc/core/SPEC.md §44.14): what longjmp's landing alone reads: the value longjmp gives (1), and a register written before the call of
# longjmp that neither function touches (7). Where it is counted in memory how often the place is come to, so that a value lost is no loop.
# exit: 15
	.text
	.globl	_start
	.type	_start,@function
_start:	leaq	buf(%rip), %rdi
	call	setjmp
	incl	times(%rip)
	cmpl	$1, times(%rip)
	jne	2f
	movl	$7, %ecx
	leaq	buf(%rip), %rdi
	movl	$1, %esi
	call	longjmp
	ud2
2:	leal	(%rcx,%rax,8), %edi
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
times:	.zero	4
