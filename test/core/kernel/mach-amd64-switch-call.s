# amd64 on the flat dialect (doc/core/SPEC.md §46.6): a tail call to what a function has returned in RAX, in a function that holds a switch and has made a sum in
# RAX before that call: the sum is not what the jump goes by (CRS23-A7-C6).
# exit: 37
	.text
	.globl	_start
	.type	_start,@function
_start:	xorl	%edi, %edi
	call	picked
	movl	%eax, %ebx
	movl	$1, %edi
	call	picked
	leal	(%rbx,%rax), %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
	.globl	picked
	.type	picked,@function
picked:	leaq	table(%rip), %rdx
	movslq	(%rdx,%rdi,4), %rax
	addq	%rdx, %rax
	jmp	*%rax
.La:	movl	$7, %eax
	ret
.Lb:	movq	%rdi, %rax
	addq	%rdx, %rax
	movq	%rax, sum(%rip)
	call	pick
	jmp	*%rax
	.size	picked, .-picked
	.globl	pick
	.type	pick,@function
pick:	movq	last(%rip), %rax
	ret
	.size	pick, .-pick
	.globl	thirty
	.type	thirty,@function
thirty:	movl	$30, %eax
	ret
	.size	thirty, .-thirty
	.section .rodata
	.p2align 2
table:	.long	.La-table, .Lb-table
	.data
	.p2align 3
last:	.quad	thirty
sum:	.quad	0
