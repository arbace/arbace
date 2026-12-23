# amd64 on the flat dialect (doc/core/SPEC.md §44.10, §46.9): the floats' state in a signal's context (fpregs, FXSAVE's words). Before a kill to itself the program holds -1/3
# and 1 on x87's stack, rounds down in x87 and up in SSE, and has raised flags; the handler starts with the first state of both units, reads
# the program's in its context and changes the control words, the flags, the number on top and an SSE register. The status names the step that is wrong.
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	leaq	act(%rip), %rsi
	leaq	handler(%rip), %rax
	movq	%rax, (%rsi)
	movq	$0x4000004, 8(%rsi)
	leaq	restorer(%rip), %rax
	movq	%rax, 16(%rsi)
	movq	$10, %rdi
	xorl	%edx, %edx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	movq	$1, %r14
	testq	%rax, %rax
	jne	fail
	fldcw	down(%rip)
	fld1
	fld1
	fdivl	three(%rip)
	fchs
	ldmxcsr	up(%rip)
	movsd	one(%rip), %xmm3
	divsd	three(%rip), %xmm3
	movq	$39, %rax
	syscall
	movq	%rax, %rdi
	movq	$10, %rsi
	movq	$62, %rax
	syscall
	# what the handler found wrong
	movq	step(%rip), %r14
	testq	%r14, %r14
	jne	fail
	movq	$20, %r14
	fnstcw	word(%rip)
	cmpw	$0xf7f, word(%rip)
	jne	fail
	movq	$21, %r14
	fnstsw	%ax
	andl	$0x7f, %eax
	cmpl	$4, %eax
	jne	fail
	# 5 on top, 1 below it as it was
	movq	$22, %r14
	fistpl	word(%rip)
	cmpl	$5, word(%rip)
	jne	fail
	fistpl	word(%rip)
	cmpl	$1, word(%rip)
	jne	fail
	movq	$23, %r14
	stmxcsr	word(%rip)
	cmpl	$0x7f81, word(%rip)
	jne	fail
	cvtsd2si	half(%rip), %eax
	cmpl	$1, %eax
	jne	fail
	movq	$24, %r14
	movq	%xmm3, %rax
	cmpq	$77, %rax
	jne	fail
	xorl	%r14d, %r14d
fail:	movq	%r14, %rdi
	movq	$60, %rax
	syscall
	ud2
	.size	_start, .-_start

	.type	handler,@function
handler:
	movq	224(%rdx), %r9
	# the handler's own: x87's empty and to the nearest, MXCSR as a program starts
	movl	$2, %ecx
	fnstcw	word(%rip)
	cmpw	$0x37f, word(%rip)
	jne	1f
	fnstsw	%ax
	testw	%ax, %ax
	jne	1f
	stmxcsr	word(%rip)
	cmpl	$0x1f80, word(%rip)
	jne	1f
	movl	$3, %ecx
	cmpw	$0x77f, (%r9)
	jne	1f
	# the inexact flag, the top at 6; C0 to C3 as they come
	movl	$4, %ecx
	movzwl	2(%r9), %eax
	andl	$0x387f, %eax
	cmpl	$0x3020, %eax
	jne	1f
	movl	$5, %ecx
	cmpw	$0xc0, 4(%r9)
	jne	1f
	movl	$6, %ecx
	movabsq	$0xaaaaaaaaaaaaaaaa, %rax
	cmpq	%rax, 32(%r9)
	jne	1f
	cmpw	$0xbffd, 40(%r9)
	jne	1f
	movl	$7, %ecx
	movabsq	$0x8000000000000000, %rax
	cmpq	%rax, 48(%r9)
	jne	1f
	cmpw	$0x3fff, 56(%r9)
	jne	1f
	movl	$8, %ecx
	cmpl	$0x5fa0, 24(%r9)
	jne	1f
	movl	$9, %ecx
	movabsq	$0x3fd5555555555556, %rax
	cmpq	%rax, 208(%r9)
	jne	1f
	xorl	%ecx, %ecx
1:	movq	%rcx, step(%rip)
	# cut off in both; a division by zero raised in x87, an invalid operation in SSE; 5 on top; 77 in XMM3
	movw	$0xf7f, (%r9)
	movzwl	2(%r9), %eax
	andl	$0xff80, %eax
	orl	$4, %eax
	movw	%ax, 2(%r9)
	movabsq	$0xa000000000000000, %rax
	movq	%rax, 32(%r9)
	movw	$0x4001, 40(%r9)
	movl	$0x7f81, 24(%r9)
	movq	$77, 208(%r9)
	ret
	.size	handler, .-handler

restorer:
	movq	$15, %rax
	syscall

	.section .rodata
	.p2align 3
one:	.quad	0x3ff0000000000000
three:	.quad	0x4008000000000000
half:	.quad	0x3ff8000000000000
up:	.long	0x5f80
down:	.word	0x77f
	.data
	.p2align 3
act:	.zero	32
step:	.quad	99
word:	.quad	0
