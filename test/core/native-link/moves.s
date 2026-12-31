# Our own writing: the start of a program that moves itself: the rows of .rela.dyn, by what .dynamic says of them, each an address less where the program begins.
	.text
	.globl	_start
	.type	_start, @function
_start:
	movq	%rsp, %rdi
1:	addq	$8, %rdi			# argv's end, then the environment's
	cmpq	$0, (%rdi)
	jne	1b
2:	addq	$8, %rdi
	cmpq	$0, (%rdi)
	jne	2b
	addq	$8, %rdi
3:	cmpq	$3, (%rdi)			# AT_PHDR
	je	4f
	addq	$16, %rdi
	jmp	3b
4:	movq	8(%rdi), %rbx
	subq	$64, %rbx			# the program headers stand behind the file's
	leaq	_DYNAMIC(%rip), %rdi
	xorl	%esi, %esi
	xorl	%edx, %edx
5:	movq	(%rdi), %rax
	testq	%rax, %rax
	je	8f
	cmpq	$7, %rax			# DT_RELA
	jne	6f
	movq	8(%rdi), %rsi
6:	cmpq	$8, %rax			# DT_RELASZ
	jne	7f
	movq	8(%rdi), %rdx
7:	addq	$16, %rdi
	jmp	5b
8:	addq	%rbx, %rsi
	addq	%rsi, %rdx
9:	cmpq	%rdx, %rsi
	jae	begin
	movq	(%rsi), %rax
	movq	16(%rsi), %rcx
	addq	%rbx, %rcx
	movq	%rcx, (%rbx,%rax)
	addq	$24, %rsi
	jmp	9b
	.size	_start, .-_start
