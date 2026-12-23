# amd64 on the flat dialect (doc/core/SPEC.md §46.6): a number kept in R11 over a call of a function that holds a switch, as a compiler keeps it which
# has seen that the function leaves R11 alone. A system call leaves R11 without a value, in a function that is called through a register: the switch,
# a jump through one, does not go there.
# exit: 25
	.text
	.globl	_start
	.type	_start,@function
_start:	movq	asks(%rip), %rax
	call	*%rax
	movl	$5, %r11d
	movl	$1, %edi
	call	picked
	addl	%r11d, %eax
	movl	%eax, %edi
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
.La:	movl	$10, %eax
	ret
.Lb:	movl	$20, %eax
	ret
	.size	picked, .-picked
	.globl	ask
	.type	ask,@function
ask:	movl	$39, %eax
	syscall
	ret
	.size	ask, .-ask
	.section .rodata
	.p2align 2
table:	.long	.La-table, .Lb-table
	.data
	.p2align 3
asks:	.quad	ask
