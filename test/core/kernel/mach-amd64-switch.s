# CRS23 A7: a compiler's switches in code for any address: a table of 32-bit distances from the table itself, of which a linked file keeps no
# names (doc/core/SPEC.md §46.6). Two in one function, the second table after the first, a number after it
# exit: 66
	.text
	.globl	_start
	.type	_start,@function
_start:	xor	%edi, %edi
	xor	%ecx, %ecx
again:	mov	%ecx, %eax
	lea	first(%rip), %rdx
	movslq	(%rdx,%rax,4), %rax
	add	%rdx, %rax
	jmp	*%rax
.La:	add	$1, %edi
	jmp	.Lnext
.Lb:	add	$2, %edi
	jmp	.Lnext
.Lc:	add	$4, %edi
.Lnext:	mov	%ecx, %eax
	xor	$3, %eax
	lea	second(%rip), %rsi
	movslq	(%rsi,%rax,4), %rax
	add	%rsi, %rax
	jmp	*%rax
.Ld:	add	$16, %edi
	jmp	.Lover
.Le:	lea	(%rdi,%rdi), %edi
.Lover:	inc	%ecx
	cmp	$4, %ecx
	jne	again
	add	number(%rip), %edi
	mov	$60, %eax
	syscall
	.size	_start, .-_start
	.section .rodata
	.p2align 2
first:	.long	.La-first, .Lb-first, .Lc-first, .La-first
second:	.long	.Ld-second, .Le-second, .Lover-second, .Ld-second
number:	.long	3
