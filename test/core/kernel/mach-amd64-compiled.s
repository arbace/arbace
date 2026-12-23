# mach-amd64-compiled.c as gcc 15.2.0 compiles it, but for its .file, .ident and .note (doc/core/SPEC.md §46.7)
# exit: 7
# stdout: "a7611f15b4442809\n"
	.text
#APP
	.text
.globl _start
.type _start,@function
_start:
	xorl %ebp, %ebp
	andq $-16, %rsp
	callq main
	movl %eax, %edi
	movl $231, %eax
	syscall
	hlt
.size _start,.-_start

#NO_APP
	.p2align 4
	.type	ck, @function
ck:
	xorq	h(%rip), %rdi
	movabsq	$1099511628211, %rax
	imulq	%rax, %rdi
	movq	%rdi, %rax
	shrq	$31, %rax
	xorq	%rdi, %rax
	movq	%rax, h(%rip)
	ret
	.size	ck, .-ck
	.p2align 4
	.type	wide_sum, @function
wide_sum:
	movq	%rsi, %r8
	movq	%rdx, %r9
	testl	%ecx, %ecx
	jle	.L6
	movslq	%ecx, %rcx
	xorl	%eax, %eax
	xorl	%edx, %edx
	salq	$3, %rcx
	.p2align 6
	.p2align 4
	.p2align 3
.L5:
	addb	$-1, %dl
	movq	(%rdi,%rax), %rdx
	adcq	(%r8,%rax), %rdx
	movq	%rdx, (%r9,%rax)
	setc	%sil
	setc	%dl
	addq	$8, %rax
	movzbl	%sil, %esi
	cmpq	%rax, %rcx
	jne	.L5
	movq	%rsi, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L6:
	xorl	%esi, %esi
	movq	%rsi, %rax
	ret
	.size	wide_sum, .-wide_sum
	.p2align 4
	.type	order, @function
order:
	subq	$8, %rsp
	cmpq	%rsi, %rdi
	jl	.L13
	movl	$1, %eax
	je	.L14
.L8:
	addq	$8, %rsp
	ret
	.p2align 4,,10
	.p2align 3
.L14:
	subq	$1, %rdi
	call	ck
	movl	$5, %eax
	jmp	.L8
.L13:
	call	ck
	movl	$-1, %eax
	jmp	.L8
	.size	order, .-order
	.p2align 4
	.type	last, @function
last:
	leal	(%rdi,%rsi,2), %eax
	leal	(%rdx,%rdx,2), %edx
	movl	%ecx, %esi
	movl	8(%rsp), %ecx
	addl	%edx, %eax
	leal	(%r8,%r8,4), %edx
	leal	(%rax,%rsi,4), %eax
	addl	%edx, %eax
	leal	(%r9,%r9,2), %edx
	leal	(%rax,%rdx,2), %eax
	leal	0(,%rcx,8), %edx
	subl	%ecx, %edx
	addl	%edx, %eax
	movslq	24(%rsp), %rdx
	cltq
	addq	16(%rsp), %rax
	addq	%rdx, %rax
	movsbq	39(%rsp), %rdx
	addq	%rdx, %rax
	cvttsd2sil	40(%rsp), %edx
	movslq	%edx, %rdx
	addq	%rdx, %rax
	movslq	48(%rsp), %rdx
	addq	%rdx, %rax
	movsbl	56(%rsp), %edx
	imull	$100, %edx, %edx
	movslq	%edx, %rdx
	addq	%rdx, %rax
	ret
	.size	last, .-last
	.p2align 4
	.type	handed, @function
handed:
	movzbl	56(%rsp), %eax
	addl	$1, 8(%rsp)
	movl	%edi, %r10d
	movl	%esi, %edi
	movl	%r9d, %esi
	movl	%r8d, %r9d
	subl	$1, %eax
	movl	%esi, %r8d
	movl	%r10d, %esi
	movsbl	%al, %eax
	movl	%eax, 56(%rsp)
	jmp	last
	.size	handed, .-handed
	.p2align 4
	.type	leaf, @function
leaf:
	xorl	%edx, %edx
	xorl	%eax, %eax
	.p2align 5
	.p2align 4
	.p2align 3
.L18:
	movslq	%eax, %rcx
	addl	$1, %eax
	movq	%rdx, -88(%rsp,%rcx,8)
	addq	%rdi, %rdx
	cmpl	$9, %eax
	jne	.L18
	movabsq	$-2049638230412172401, %rax
	mulq	%rdi
	movq	%rdx, %rax
	andq	$-8, %rdx
	shrq	$3, %rax
	addq	%rax, %rdx
	movq	%rdi, %rax
	subq	%rdx, %rax
	movq	-88(%rsp,%rax,8), %rax
	movq	-24(%rsp), %rdx
	addq	%rdx, %rax
	ret
	.size	leaf, .-leaf
	.p2align 4
	.type	lanes, @function
lanes:
	movq	%rsi, %r8
	xorl	%eax, %eax
	movq	%rdx, %rsi
.L21:
	movdqu	(%r8,%rax), %xmm0
	movdqu	16(%rdi,%rax,2), %xmm4
	movdqa	%xmm0, %xmm3
	movdqa	%xmm0, %xmm2
	psraw	$15, %xmm3
	punpckhwd	%xmm3, %xmm2
	punpcklwd	%xmm3, %xmm0
	movdqu	(%rdi,%rax,2), %xmm3
	movdqa	%xmm2, %xmm1
	pcmpgtd	%xmm4, %xmm1
	pand	%xmm1, %xmm2
	pandn	%xmm4, %xmm1
	por	%xmm2, %xmm1
	movdqa	%xmm0, %xmm2
	pcmpgtd	%xmm3, %xmm2
	movups	%xmm1, 16(%rsi,%rax,2)
	pand	%xmm2, %xmm0
	pandn	%xmm3, %xmm2
	por	%xmm0, %xmm2
	movups	%xmm2, (%rsi,%rax,2)
	addq	$16, %rax
	cmpq	$64, %rax
	jne	.L21
	movl	$32, %eax
	.p2align 5
	.p2align 4
	.p2align 3
.L22:
	movswl	(%r8,%rax,2), %edx
	movl	(%rdi,%rax,4), %ecx
	cmpl	%ecx, %edx
	cmovl	%ecx, %edx
	movl	%edx, (%rsi,%rax,4)
	addq	$1, %rax
	cmpq	$36, %rax
	jne	.L22
	pcmpeqd	%xmm5, %xmm5
	movl	$4, %edi
	pxor	%xmm6, %xmm6
	movdqa	.LC0(%rip), %xmm3
	movd	%edi, %xmm4
	leaq	128(%rsi), %rax
	leaq	-16(%rsi), %rdx
	psrld	$30, %xmm5
	pshufd	$0, %xmm4, %xmm4
	.p2align 4
	.p2align 3
.L23:
	movdqu	(%rax), %xmm7
	movdqa	%xmm3, %xmm1
	subq	$16, %rax
	paddd	%xmm4, %xmm3
	pand	%xmm5, %xmm1
	pshufd	$27, %xmm7, %xmm2
	movdqa	%xmm1, %xmm0
	pmuludq	%xmm2, %xmm0
	psrlq	$32, %xmm1
	psrlq	$32, %xmm2
	pmuludq	%xmm2, %xmm1
	pshufd	$8, %xmm0, %xmm0
	pshufd	$8, %xmm1, %xmm1
	punpckldq	%xmm1, %xmm0
	movdqa	%xmm0, %xmm2
	movdqa	%xmm0, %xmm1
	psrad	$31, %xmm2
	punpckldq	%xmm2, %xmm1
	punpckhdq	%xmm2, %xmm0
	paddq	%xmm6, %xmm1
	movdqa	%xmm1, %xmm6
	paddq	%xmm0, %xmm6
	cmpq	%rdx, %rax
	jne	.L23
	movdqa	%xmm6, %xmm0
	psrldq	$8, %xmm0
	paddq	%xmm0, %xmm6
	movq	%xmm6, %rax
	ret
	.size	lanes, .-lanes
	.section	.text.unlikely,"ax",@progbits
.LCOLDB3:
	.text
.LHOTB3:
	.p2align 4
	.type	pick, @function
pick:
	subq	$24, %rsp
	cmpq	$5, %rdi
	ja	.L36
	leaq	.L30(%rip), %rdx
	movslq	(%rdx,%rdi,4), %rax
	addq	%rdx, %rax
	jmp	*%rax
	.section	.rodata
	.align 4
	.align 4
.L30:
	.long	.L35-.L30
	.long	.L34-.L30
	.long	.L33-.L30
	.long	.L32-.L30
	.long	.L31-.L30
	.long	.L29-.L30
	.text
	.p2align 4,,10
	.p2align 3
.L34:
	movq	%rsi, %rdi
	movq	%rsi, 8(%rsp)
	call	ck
	movq	8(%rsp), %rsi
.L33:
	leaq	(%rsi,%rsi,2), %rax
.L27:
	addq	$24, %rsp
	ret
	.p2align 4,,10
	.p2align 3
.L32:
	movq	%rsi, %rax
	addq	$24, %rsp
	notq	%rax
	ret
	.p2align 4,,10
	.p2align 3
.L31:
	movl	$4, %edi
	movq	%rsi, 8(%rsp)
	call	ck
	movq	8(%rsp), %rax
	addq	$24, %rsp
	shrq	$3, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L29:
	movq	%rsi, %rax
	addq	$24, %rsp
	xorq	$85, %rax
	ret
	.p2align 4,,10
	.p2align 3
.L35:
	leaq	7(%rsi), %rax
	addq	$24, %rsp
	ret
	.section	.text.unlikely
	.type	pick.cold, @function
pick.cold:
.L36:
	movl	$1, %eax
	jmp	.L27
	.text
	.size	pick, .-pick
	.section	.text.unlikely
	.size	pick.cold, .-pick.cold
.LCOLDE3:
	.text
.LHOTE3:
	.section	.rodata.str1.1,"aMS",@progbits,1
.LC12:
	.string	"0123456789abcdef"
	.section	.text.startup,"ax",@progbits
	.p2align 4
	.globl	main
	.type	main, @function
main:
	pushq	%rbp
	movl	$5, %ecx
	leaq	r.3(%rip), %rdx
	leaq	b.4(%rip), %rsi
	pushq	%rbx
	leaq	a.5(%rip), %rdi
	leaq	r.3(%rip), %rbx
	leaq	40(%rbx), %rbp
	subq	$88, %rsp
	call	wide_sum
	movq	%rax, %rdi
	call	ck
.L39:
	movq	(%rbx), %rdi
	addq	$8, %rbx
	call	ck
	cmpq	%rbp, %rbx
	jne	.L39
	movq	$-2, %rbp
.L40:
	movq	%rbp, %rdi
	xorl	%esi, %esi
	call	order
	movq	%rbp, %rsi
	addq	$1, %rbp
	movabsq	$4611686018427387904, %rdi
	movl	%eax, %ebx
	call	order
	addl	%eax, %ebx
	movslq	%ebx, %rdi
	call	ck
	cmpq	$3, %rbp
	jne	.L40
	movq	.LC4(%rip), %rax
	movl	$-20, 56(%rsp)
	movabsq	$7523094288207667809, %rsi
	subq	$8, %rsp
	movl	$9, %edx
	movq	%rsi, 68(%rsp)
	movl	$5, %r8d
	movl	$4, %ecx
	movl	$2, %esi
	movl	$1, %edi
	movl	$4, %ebx
	movq	$1000, 56(%rsp)
	movl	$7039593, 76(%rsp)
	movl	$6, %r9d
	pushq	$3
	pushq	%rdx
	movl	$3, %edx
	pushq	%rax
	subq	$24, %rsp
	movdqa	104(%rsp), %xmm0
	movq	120(%rsp), %rax
	movups	%xmm0, (%rsp)
	movq	%rax, 16(%rsp)
	pushq	$7
	call	handed
	addq	$64, %rsp
	movq	%rax, %rdi
	call	ck
	movl	$13, %edi
	call	leaf
	movq	%rax, %rdi
	call	ck
	movd	%ebx, %xmm15
	movl	$680390859, %ebx
	movl	$8, %r8d
	movd	%ebx, %xmm7
	movl	$-50, %ebx
	movd	%r8d, %xmm4
	movdqa	.LC0(%rip), %xmm5
	movd	%ebx, %xmm12
	movl	$128207979, %ebx
	pshufd	$0, %xmm7, %xmm7
	leaq	x.2(%rip), %rdi
	movd	%ebx, %xmm6
	leaq	y.1(%rip), %rsi
	movdqa	%xmm7, %xmm11
	movq	%rdi, %rax
	movl	$-1900574, %ebx
	pshufd	$0, %xmm6, %xmm6
	movdqa	%xmm6, %xmm10
	pshufd	$0, %xmm4, %xmm4
	movd	%ebx, %xmm14
	movq	%rsi, %rdx
	movaps	%xmm4, (%rsp)
	leaq	128(%rdi), %rcx
	psrad	$31, %xmm11
	psrad	$31, %xmm10
	pshufd	$0, %xmm15, %xmm15
	pshufd	$0, %xmm12, %xmm12
	pshufd	$0, %xmm14, %xmm14
.L41:
	movdqa	%xmm5, %xmm0
	movdqa	%xmm5, %xmm1
	movdqa	%xmm5, %xmm2
	addq	$32, %rax
	pslld	$2, %xmm0
	paddd	%xmm15, %xmm1
	movdqa	%xmm11, %xmm9
	addq	$16, %rdx
	paddd	%xmm5, %xmm0
	movdqa	%xmm1, %xmm3
	movdqa	%xmm1, %xmm4
	pslld	$2, %xmm0
	pslld	$2, %xmm3
	movdqa	%xmm11, %xmm13
	psubd	%xmm5, %xmm0
	paddd	%xmm1, %xmm3
	pslld	$5, %xmm4
	pslld	$2, %xmm0
	pslld	$2, %xmm3
	psubd	%xmm1, %xmm4
	paddd	%xmm5, %xmm0
	psubd	%xmm1, %xmm3
	pslld	$5, %xmm2
	movdqa	%xmm0, %xmm8
	pmuludq	%xmm0, %xmm9
	psubd	%xmm5, %xmm2
	psrad	$31, %xmm8
	pslld	$2, %xmm3
	paddd	(%rsp), %xmm5
	pmuludq	%xmm7, %xmm8
	paddd	%xmm1, %xmm3
	movdqa	%xmm0, %xmm1
	pmuludq	%xmm7, %xmm1
	paddq	%xmm9, %xmm8
	psllq	$32, %xmm8
	paddq	%xmm8, %xmm1
	movdqa	%xmm0, %xmm8
	psrlq	$32, %xmm8
	movdqa	%xmm8, %xmm9
	pmuludq	%xmm8, %xmm13
	psrad	$31, %xmm9
	pmuludq	%xmm7, %xmm8
	pmuludq	%xmm7, %xmm9
	paddq	%xmm13, %xmm9
	psllq	$32, %xmm9
	paddq	%xmm9, %xmm8
	movdqa	%xmm11, %xmm9
	shufps	$221, %xmm8, %xmm1
	pshufd	$216, %xmm1, %xmm1
	psrad	$4, %xmm1
	movdqa	%xmm1, %xmm8
	pslld	$1, %xmm8
	paddd	%xmm1, %xmm8
	pslld	$3, %xmm8
	paddd	%xmm1, %xmm8
	pslld	$2, %xmm8
	paddd	%xmm8, %xmm1
	movdqa	%xmm11, %xmm8
	psubd	%xmm1, %xmm0
	pmuludq	%xmm3, %xmm8
	movdqa	%xmm3, %xmm1
	psrad	$31, %xmm1
	paddd	%xmm12, %xmm0
	pmuludq	%xmm7, %xmm1
	movaps	%xmm0, -32(%rax)
	movdqa	%xmm3, %xmm0
	pmuludq	%xmm7, %xmm0
	paddq	%xmm8, %xmm1
	psllq	$32, %xmm1
	paddq	%xmm1, %xmm0
	movdqa	%xmm3, %xmm1
	psrlq	$32, %xmm1
	movdqa	%xmm1, %xmm8
	pmuludq	%xmm1, %xmm9
	psrad	$31, %xmm8
	pmuludq	%xmm7, %xmm1
	pmuludq	%xmm7, %xmm8
	paddq	%xmm9, %xmm8
	psllq	$32, %xmm8
	paddq	%xmm8, %xmm1
	movdqa	%xmm10, %xmm8
	shufps	$221, %xmm1, %xmm0
	pshufd	$216, %xmm0, %xmm0
	psrad	$4, %xmm0
	movdqa	%xmm0, %xmm1
	pslld	$1, %xmm1
	paddd	%xmm0, %xmm1
	pslld	$3, %xmm1
	paddd	%xmm0, %xmm1
	pslld	$2, %xmm1
	paddd	%xmm1, %xmm0
	movdqa	%xmm2, %xmm1
	psubd	%xmm0, %xmm3
	psrad	$31, %xmm1
	movdqa	%xmm2, %xmm0
	pmuludq	%xmm6, %xmm1
	pmuludq	%xmm6, %xmm0
	paddd	%xmm12, %xmm3
	movaps	%xmm3, -16(%rax)
	movdqa	%xmm10, %xmm3
	pmuludq	%xmm2, %xmm3
	paddq	%xmm3, %xmm1
	psllq	$32, %xmm1
	paddq	%xmm1, %xmm0
	movdqa	%xmm2, %xmm1
	psrlq	$32, %xmm1
	movdqa	%xmm1, %xmm3
	pmuludq	%xmm1, %xmm8
	psrad	$31, %xmm3
	pmuludq	%xmm6, %xmm1
	pmuludq	%xmm6, %xmm3
	paddq	%xmm8, %xmm3
	movdqa	%xmm10, %xmm8
	psllq	$32, %xmm3
	paddq	%xmm3, %xmm1
	movdqa	%xmm10, %xmm3
	shufps	$221, %xmm1, %xmm0
	pshufd	$216, %xmm0, %xmm0
	pmuludq	%xmm4, %xmm3
	psrad	$1, %xmm0
	movdqa	%xmm0, %xmm1
	pslld	$4, %xmm1
	paddd	%xmm0, %xmm1
	pslld	$2, %xmm1
	psubd	%xmm0, %xmm1
	psubd	%xmm1, %xmm2
	movdqa	%xmm4, %xmm1
	movdqa	%xmm2, %xmm0
	pmuludq	%xmm6, %xmm1
	movdqa	%xmm4, %xmm2
	psrad	$31, %xmm2
	pmuludq	%xmm6, %xmm2
	paddq	%xmm3, %xmm2
	psllq	$32, %xmm2
	paddq	%xmm2, %xmm1
	movdqa	%xmm4, %xmm2
	psrlq	$32, %xmm2
	movdqa	%xmm2, %xmm3
	pmuludq	%xmm2, %xmm8
	psrad	$31, %xmm3
	pmuludq	%xmm6, %xmm2
	pmuludq	%xmm6, %xmm3
	paddq	%xmm8, %xmm3
	psllq	$32, %xmm3
	paddq	%xmm3, %xmm2
	shufps	$221, %xmm2, %xmm1
	pshufd	$216, %xmm1, %xmm1
	psrad	$1, %xmm1
	movdqa	%xmm1, %xmm2
	pslld	$4, %xmm2
	paddd	%xmm1, %xmm2
	pslld	$2, %xmm2
	psubd	%xmm1, %xmm2
	movdqa	%xmm0, %xmm1
	psubd	%xmm2, %xmm4
	punpcklwd	%xmm4, %xmm0
	punpckhwd	%xmm4, %xmm1
	movdqa	%xmm0, %xmm2
	punpcklwd	%xmm1, %xmm0
	punpckhwd	%xmm1, %xmm2
	punpcklwd	%xmm2, %xmm0
	paddw	%xmm14, %xmm0
	movaps	%xmm0, -16(%rdx)
	cmpq	%rcx, %rax
	jne	.L41
	movdqa	.LC10(%rip), %xmm0
	movq	.LC11(%rip), %rax
	xorl	%ebp, %ebp
	xorl	%ebx, %ebx
	leaq	d.0(%rip), %rdx
	movaps	%xmm0, 128+x.2(%rip)
	movq	%rax, 64+y.1(%rip)
	call	lanes
	movq	%rax, %rdi
	call	ck
	.p2align 4
	.p2align 3
.L42:
	movq	%rbp, %rsi
	movq	%rbx, %rdi
	addq	$1, %rbx
	addq	$11, %rbp
	call	pick
	movq	%rax, %rdi
	call	ck
	cmpq	$8, %rbx
	jne	.L42
	leaq	16(%rsp), %rsi
	leaq	32(%rsp), %r8
	movq	h(%rip), %r9
	movl	$60, %ecx
	movq	%rsi, %rax
	leaq	.LC12(%rip), %rdi
	.p2align 5
	.p2align 4
	.p2align 3
.L43:
	movq	%r9, %rdx
	addq	$1, %rax
	shrq	%cl, %rdx
	subl	$4, %ecx
	andl	$15, %edx
	movzbl	(%rdi,%rdx), %edx
	movb	%dl, -1(%rax)
	cmpq	%rax, %r8
	jne	.L43
	movb	$10, 32(%rsp)
	movl	$1, %edi
	movl	$17, %edx
#APP
# 62 "mach-amd64-compiled.c" 1
	movl $1, %eax
	syscall
# 0 "" 2
#NO_APP
	addq	$88, %rsp
	movl	$7, %eax
	popq	%rbx
	popq	%rbp
	ret
	.size	main, .-main
	.local	d.0
	.comm	d.0,144,32
	.local	y.1
	.comm	y.1,72,32
	.local	x.2
	.comm	x.2,144,32
	.local	r.3
	.comm	r.3,40,32
	.data
	.align 32
	.type	b.4, @object
	.size	b.4, 40
b.4:
	.quad	1
	.quad	-6
	.quad	-1
	.quad	-9223372036854775808
	.quad	2
	.align 32
	.type	a.5, @object
	.size	a.5, 40
a.5:
	.quad	-1
	.quad	5
	.quad	-1
	.quad	-9223372036854775808
	.quad	9
	.align 8
	.type	h, @object
	.size	h, 8
h:
	.quad	-3750763034362895579
	.section	.rodata.cst16,"aM",@progbits,16
	.align 16
.LC0:
	.long	0
	.long	1
	.long	2
	.long	3
	.section	.rodata.cst8,"aM",@progbits,8
	.align 8
.LC4:
	.long	0
	.long	1074003968
	.section	.rodata.cst16
	.align 16
.LC10:
	.long	-10
	.long	-34
	.long	43
	.long	19
	.section	.rodata.cst8
	.align 8
.LC11:
	.value	24
	.value	-12
	.value	19
	.value	-17
