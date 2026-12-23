# amd64 on the flat dialect (doc/core/SPEC.md §46.9): MXCSR. The four modes of rounding in a table, each with what the operations and the conversions then give; then
# the flags. The status names what is wrong: 1 a sum of doubles, 2 a quotient of floats, 3 a root, 4 a whole number to a float, 5 a double to a float, 6 a double to a
# whole number by the mode, 7 the same cut off, 8 four floats at once, 9 stmxcsr at the start or after ldmxcsr, 10 a flag not raised, 11 one that does not stay, 12 one that ldmxcsr
# has not cleared.
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$9, %edi
	stmxcsr	got(%rip)
	cmpl	$0x1f80, got(%rip)
	jne	bad
	leaq	modes(%rip), %rbx
	xorl	%r12d, %r12d
1:	ldmxcsr	(%rbx)
	movl	$1, %edi
	movsd	one(%rip), %xmm0
	addsd	small(%rip), %xmm0
	movq	%xmm0, %rax
	cmpq	8(%rbx), %rax
	jne	bad
	movl	$2, %edi
	movss	minus(%rip), %xmm1
	divss	three(%rip), %xmm1
	movd	%xmm1, %eax
	cmpl	16(%rbx), %eax
	jne	bad
	movl	$3, %edi
	movsd	two(%rip), %xmm2
	sqrtsd	%xmm2, %xmm2
	movq	%xmm2, %rax
	cmpq	24(%rbx), %rax
	jne	bad
	movl	$4, %edi
	movl	$0x1000001, %eax
	cvtsi2ssl	%eax, %xmm3
	movd	%xmm3, %eax
	cmpl	20(%rbx), %eax
	jne	bad
	movl	$5, %edi
	cvtsd2ss	tenth(%rip), %xmm4
	movd	%xmm4, %eax
	cmpl	4(%rbx), %eax
	jne	bad
	movl	$6, %edi
	cvtsd2si	half(%rip), %eax
	cmpl	32(%rbx), %eax
	jne	bad
	movl	$7, %edi
	cvttsd2si	half(%rip), %eax
	cmpl	$-2, %eax
	jne	bad
	movl	$8, %edi
	movaps	four(%rip), %xmm5
	addps	eps(%rip), %xmm5
	movaps	%xmm5, sums(%rip)
	movl	sums(%rip), %eax
	cmpl	36(%rbx), %eax
	jne	bad
	movl	sums+12(%rip), %eax
	cmpl	40(%rbx), %eax
	jne	bad
	# the precision flag alone, and the mode
	movl	$9, %edi
	stmxcsr	got(%rip)
	movl	(%rbx), %eax
	orl	$32, %eax
	cmpl	got(%rip), %eax
	jne	bad
	addq	$48, %rbx
	incl	%r12d
	cmpl	$4, %r12d
	jne	1b
	# a division by zero raises its flag, an exact sum after it leaves that where it is
	ldmxcsr	modes(%rip)
	movl	$10, %edi
	movsd	one(%rip), %xmm0
	xorps	%xmm1, %xmm1
	divsd	%xmm1, %xmm0
	stmxcsr	got(%rip)
	cmpl	$0x1f84, got(%rip)
	jne	bad
	movl	$11, %edi
	movsd	one(%rip), %xmm0
	addsd	one(%rip), %xmm0
	ucomisd	nan(%rip), %xmm0
	stmxcsr	got(%rip)
	cmpl	$0x1f84, got(%rip)
	jne	bad
	movl	$12, %edi
	ldmxcsr	modes(%rip)
	addsd	one(%rip), %xmm0
	stmxcsr	got(%rip)
	cmpl	$0x1f80, got(%rip)
	jne	bad
	xorl	%edi, %edi
bad:	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
	.section .rodata
	.p2align 4
four:	.long	0x3f800000, 0x3f800000, 0x3f800000, 0xbf800000
eps:	.long	0x33000000, 0x33000000, 0x33000000, 0xb3000000
	# MXCSR, a tenth, 1 + 2^-60, -1/3, 2^24 + 1, the root of 2, -2.5, 1 + 2^-25, its negative
	.p2align 3
modes:	.long	0x1f80, 0x3dcccccd
	.quad	0x3ff0000000000000
	.long	0xbeaaaaab, 0x4b800000
	.quad	0x3ff6a09e667f3bcd
	.long	-2, 0x3f800000, 0xbf800000, 0
	.long	0x3f80, 0x3dcccccc
	.quad	0x3ff0000000000000
	.long	0xbeaaaaab, 0x4b800000
	.quad	0x3ff6a09e667f3bcc
	.long	-3, 0x3f800000, 0xbf800001, 0
	.long	0x5f80, 0x3dcccccd
	.quad	0x3ff0000000000001
	.long	0xbeaaaaaa, 0x4b800001
	.quad	0x3ff6a09e667f3bcd
	.long	-2, 0x3f800001, 0xbf800000, 0
	.long	0x7f80, 0x3dcccccc
	.quad	0x3ff0000000000000
	.long	0xbeaaaaaa, 0x4b800000
	.quad	0x3ff6a09e667f3bcc
	.long	-2, 0x3f800000, 0xbf800000, 0
one:	.quad	0x3ff0000000000000
small:	.quad	0x3c30000000000000
two:	.quad	0x4000000000000000
tenth:	.quad	0x3fb999999999999a
half:	.quad	0xc004000000000000
nan:	.quad	0x7ff8000000000000
minus:	.long	0xbf800000
three:	.long	0x40400000
	.data
	.p2align 4
sums:	.long	0, 0, 0, 0
got:	.long	0
