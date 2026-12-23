# amd64 on the flat dialect (doc/core/SPEC.md §46.6): a switch two of whose cases are in the function's cold part, a symbol of its own as gcc -O2 makes them: one is that
# part's first address, one is in its middle. The function has two names, and the part is named after the second. RBX is the function's own, kept over all of it.
# exit: 42
	.text
	.globl	_start
	.type	_start,@function
_start:	xorl	%ebx, %ebx
	xorl	%r12d, %r12d
1:	movl	%ebx, %edi
	call	zeroth
	addl	%eax, %r12d
	incl	%ebx
	cmpl	$3, %ebx
	jne	1b
	movl	%r12d, %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
	.globl	zeroth
	.type	zeroth,@function
	.globl	picked
	.type	picked,@function
zeroth:
picked:	pushq	%rbx
	movl	$10, %ebx
	leaq	table(%rip), %rdx
	movl	%edi, %edi
	movslq	(%rdx,%rdi,4), %rax
	addq	%rdx, %rax
	jmp	*%rax
.La:	incl	%ebx
.Lend:	movl	%ebx, %eax
	popq	%rbx
	ret
	.size	picked, .-picked
	.section .text.unlikely,"ax",@progbits
	.type	picked.cold,@function
picked.cold:
.Lb:	addl	$2, %ebx
	jmp	.Lend
.Lc:	addl	$9, %ebx
	jmp	.Lend
	.size	picked.cold, .-picked.cold
	.section .rodata
	.p2align 2
table:	.long	.La-table, .Lb-table, .Lc-table
