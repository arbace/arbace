# Addresses of code that compiled C keeps in data (CRS23, doc/core/SPEC.md §46.7; the shapes are gcc 15.2.0's -O2, found by random programs):
# a switch one of whose cases is in the function's cold part, NAME.cold; a function's address in a packed struct, off its boundary; labels kept as
# distances from a label of the code, `static const int tab[] = { &&L1 - &&L0, ... }; goto *(&&L0 + tab[i])`. And a register that a
# system call left with no defined value, made 0 by an xor of itself: no read of it
# exit: 42
	.text
	.globl	_start
	.type	_start,@function
_start:	xor	%ebx, %ebx
	xor	%r12d, %r12d
1:	mov	%r12d, %edi
	call	choose
	add	%eax, %ebx
	inc	%r12d
	cmp	$3, %r12d
	jne	1b
	mov	$5, %edi
	call	*held+1(%rip)
	add	%eax, %ebx
	mov	$2, %edi
	call	labels
	add	%eax, %ebx
	mov	$39, %eax
	syscall
	call	zero
	lea	(%rbx,%rax), %edi
	mov	$231, %eax
	syscall
	hlt
	.size	_start, .-_start

	.type	choose,@function
choose:	lea	cases(%rip), %rdx
	mov	%edi, %eax
	movslq	(%rdx,%rax,4), %rax
	add	%rdx, %rax
	jmp	*%rax
.La:	mov	$1, %eax
	ret
.Lb:	mov	$2, %eax
.Lback:	add	$1, %eax
	ret
	.size	choose, .-choose

	.type	twice,@function
twice:	lea	(%rdi,%rdi), %eax
	ret
	.size	twice, .-twice

	.type	zero,@function
zero:	xor	%r11d, %r11d
.Lcarry:
	sbb	%rcx, %rcx
	lea	(%r11,%rcx), %eax
	ret
	.size	zero, .-zero

	.type	labels,@function
labels:	xor	%eax, %eax
	lea	distances(%rip), %rcx
	lea	.L0(%rip), %rsi
.Lgo:	movslq	(%rcx,%rdi,4), %rdx
	add	%rsi, %rdx
	jmp	*%rdx
.L0:	add	$1, %eax
	ret
.L1:	add	$4, %eax
	xor	%edi, %edi
	jmp	.Lgo
.L2:	add	$10, %eax
	mov	$1, %edi
	jmp	.Lgo
	.size	labels, .-labels

	.section	.text.unlikely,"ax",@progbits
	.type	choose.cold,@function
choose.cold:
	ud2
.Lc:	mov	$12, %eax
	jmp	.Lback
	.size	choose.cold, .-choose.cold

	.section	.rodata,"a",@progbits
	.align	4
cases:	.long	.La-cases
	.long	.Lb-cases
	.long	.Lc-cases
distances:
	.long	.L0-.L0
	.long	.L1-.L0
	.long	.L2-.L0

	.data
	.align	8
held:	.byte	1
	.quad	twice
	# as a double's bytes may read, off its boundary: no place that anything goes to, and what stands there reads a flag
	.byte	0
	.quad	.Lcarry
