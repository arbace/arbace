# mach-longjmp.c's PART 1 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): a jump over 0, 1 and 5 frames, a value of 0, one buffer three times, six frames' buffers, through a pointer, two landings
# exit: 0
	.att_syntax
                                        # Start of file scope inline assembly
	.text
	.globl	_start
_start:
	xorl	%ebp, %ebp
	andq	$-16, %rsp
	callq	main
	movl	%eax, %edi
	movl	$231, %eax
	syscall
	ud2
	.type	setjmp,@function
setjmp:
	movq	%rbx, (%rdi)
	movq	%rbp, 8(%rdi)
	movq	%r12, 16(%rdi)
	movq	%r13, 24(%rdi)
	movq	%r14, 32(%rdi)
	movq	%r15, 40(%rdi)
	leaq	8(%rsp), %rdx
	movq	%rdx, 48(%rdi)
	movq	(%rsp), %rdx
	movq	%rdx, 56(%rdi)
	xorl	%eax, %eax
	retq
	.type	longjmp,@function
longjmp:
	xorl	%eax, %eax
	cmpl	$1, %esi
	adcl	%esi, %eax
	movq	(%rdi), %rbx
	movq	8(%rdi), %rbp
	movq	16(%rdi), %r12
	movq	24(%rdi), %r13
	movq	32(%rdi), %r14
	movq	40(%rdi), %r15
	movq	48(%rdi), %rsp
	jmpq	*56(%rdi)
	.type	sigsetjmp,@function
sigsetjmp:
	testl	%esi, %esi
	je	.Ltmp0
	popq	64(%rdi)
	movq	%rbx, 80(%rdi)
	movq	%rdi, %rbx
	callq	setjmp
	pushq	64(%rbx)
	movq	%rbx, %rdi
	movl	%eax, %esi
	movq	80(%rbx), %rbx
	jmp	sigsetjmp_tail
.Ltmp0:
	jmp	setjmp
	.type	restorer,@function
restorer:
	movl	$15, %eax
	syscall
	ud2
                                        # End of file scope inline assembly
	.globl	sigsetjmp_tail                  # -- Begin function sigsetjmp_tail
	.prefalign	4, .Lfunc_end0, nop
	.type	sigsetjmp_tail,@function
sigsetjmp_tail:                         # @sigsetjmp_tail
# %bb.0:
	movl	%esi, %r8d
	leaq	272(%rdi), %rdx
	xorl	%eax, %eax
	testl	%esi, %esi
	movq	%rdx, %rsi
	cmoveq	%rax, %rsi
	cmovneq	%rax, %rdx
	movl	$14, %eax
	movl	$2, %edi
	movl	$8, %r10d
	#APP
	syscall
	#NO_APP
	movl	%r8d, %eax
	retq
.Lfunc_end0:
	.size	sigsetjmp_tail, .Lfunc_end0-sigsetjmp_tail
                                        # -- End function
	.globl	main                            # -- Begin function main
	.prefalign	4, .Lfunc_end1, nop
	.type	main,@function
main:                                   # @main
# %bb.0:
	pushq	%rax
	movl	$21, %edx
	xorl	%edi, %edi
	movl	$4, %esi
	callq	over
	movl	%eax, %ecx
	movl	$1, %eax
	cmpl	$4, %ecx
	jne	.LBB1_12
# %bb.1:
	movl	$22, %edx
	movl	$1, %edi
	movl	$6, %esi
	callq	over
	movl	%eax, %ecx
	movl	$2, %eax
	cmpl	$6, %ecx
	jne	.LBB1_12
# %bb.2:
	movl	$23, %edx
	movl	$5, %edi
	movl	$7, %esi
	callq	over
	movl	%eax, %ecx
	movl	$3, %eax
	cmpl	$7, %ecx
	jne	.LBB1_12
# %bb.3:
	movl	$24, %edx
	movl	$1, %edi
	xorl	%esi, %esi
	callq	over
	movl	%eax, %ecx
	movl	$4, %eax
	cmpl	$1, %ecx
	jne	.LBB1_12
# %bb.4:
	movl	$25, %edx
	movl	$3, %edi
	movl	$-9, %esi
	callq	over
	movl	%eax, %ecx
	movl	$5, %eax
	cmpl	$-9, %ecx
	jne	.LBB1_12
# %bb.5:
	callq	twice
	movl	%eax, %ecx
	movl	$6, %eax
	cmpl	$3, %ecx
	jne	.LBB1_12
# %bb.6:
	xorl	%edi, %edi
	movl	$1, %esi
	movl	$6, %edx
	callq	nest
	movl	%eax, %ecx
	movl	$7, %eax
	cmpl	$610, %ecx                      # imm = 0x262
	jne	.LBB1_12
# %bb.7:
	xorl	%edi, %edi
	movl	$1, %esi
	movl	$3, %edx
	callq	nest
	movl	%eax, %ecx
	movl	$8, %eax
	cmpl	$307, %ecx                      # imm = 0x133
	jne	.LBB1_12
# %bb.8:
	xorl	%edi, %edi
	movl	$1, %esi
	movl	$1, %edx
	callq	nest
	movl	%eax, %ecx
	movl	$9, %eax
	cmpl	$105, %ecx
	jne	.LBB1_12
# %bb.9:
	callq	two
	movl	%eax, %ecx
	movl	$10, %eax
	cmpl	$4, %ecx
	jne	.LBB1_12
# %bb.10:
	callq	again
	movl	%eax, %ecx
	movl	$11, %eax
	cmpl	$11, %ecx
	jne	.LBB1_12
# %bb.11:
	movl	came_back(%rip), %ecx
	testl	%ecx, %ecx
	movl	$12, %eax
	cmovel	%ecx, %eax
.LBB1_12:
	popq	%rcx
	retq
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0                          # -- Begin function over
.LCPI2_0:
	.quad	0x3fd0000000000000              # double 0.25
.LCPI2_1:
	.quad	0x4010000000000000              # double 4
	.text
	.prefalign	4, .Lfunc_end2, nop
	.type	over,@function
over:                                   # @over
# %bb.0:
	pushq	%rbp
	pushq	%r15
	pushq	%r14
	pushq	%r13
	pushq	%r12
	pushq	%rbx
	pushq	%rax
	movq	%rdx, %rbx
	movl	%esi, %r14d
	movl	%edi, %ebp
	leaq	(%rdx,%rdx,4), %r15
	movq	%r15, %r12
	#APP
	#NO_APP
	movq	%rdx, %r13
	#APP
	#NO_APP
	movl	$0, 4(%rsp)
	movl	$A, %edi
	callq	setjmp
	incl	4(%rsp)
	testl	%eax, %eax
	je	.LBB2_1
# %bb.2:
	movl	4(%rsp), %edx
	movl	$-2, %ecx
	cmpl	$2, %edx
	jne	.LBB2_6
# %bb.3:
	cmpq	%r15, %r12
	jne	.LBB2_6
# %bb.4:
	cvtsi2sd	%r13, %xmm0
	mulsd	.LCPI2_0(%rip), %xmm0
	mulsd	.LCPI2_1(%rip), %xmm0
	cvtsi2sd	%rbx, %xmm1
	ucomisd	%xmm1, %xmm0
	jne	.LBB2_6
# %bb.5:
	movl	%eax, %ecx
	jmp	.LBB2_6
.LBB2_1:
	movslq	%r14d, %rsi
	leaq	1(%rbx), %rdx
	addq	$2, %rbx
	movl	%ebp, %edi
	movq	%rbx, %rcx
	callq	deep
	movl	$-1, %ecx
.LBB2_6:
	movl	%ecx, %eax
	addq	$8, %rsp
	popq	%rbx
	popq	%r12
	popq	%r13
	popq	%r14
	popq	%r15
	popq	%rbp
	retq
.Lfunc_end2:
	.size	over, .Lfunc_end2-over
                                        # -- End function
	.prefalign	4, .Lfunc_end3, nop     # -- Begin function twice
	.type	twice,@function
twice:                                  # @twice
# %bb.0:
	pushq	%rax
	movl	$0, 4(%rsp)
	movl	$A, %edi
	callq	setjmp
	movl	$-1, %ecx
	cmpl	4(%rsp), %eax
	jne	.LBB3_4
# %bb.1:
	movl	4(%rsp), %eax
	cmpl	$2, %eax
	jg	.LBB3_3
# %bb.2:
	incl	4(%rsp)
	movl	4(%rsp), %edi
	movslq	4(%rsp), %rsi
	movl	$7, %edx
	movl	$9, %ecx
	callq	deep
.LBB3_3:
	movl	4(%rsp), %ecx
.LBB3_4:
	movl	%ecx, %eax
	popq	%rcx
	retq
.Lfunc_end3:
	.size	twice, .Lfunc_end3-twice
                                        # -- End function
	.prefalign	4, .Lfunc_end4, nop     # -- Begin function nest
	.type	nest,@function
nest:                                   # @nest
# %bb.0:
	pushq	%rbp
	pushq	%r14
	pushq	%rbx
	subq	$416, %rsp                      # imm = 0x1A0
	movl	%edx, %ebx
	movl	%esi, %ebp
	movq	%rdi, 400(%rsp)
	movl	%esi, 408(%rsp)
	movq	%rsp, %r14
	movq	%r14, %rdi
	callq	setjmp
	testl	%eax, %eax
	je	.LBB4_2
# %bb.1:
	imull	$100, %ebp, %ecx
	addl	%ecx, %eax
	jmp	.LBB4_8
.LBB4_2:
	cmpl	$6, %ebp
	je	.LBB4_3
# %bb.7:
	incl	%ebp
	movq	%rsp, %rdi
	movl	%ebp, %esi
	movl	%ebx, %edx
	callq	nest
	incl	%eax
.LBB4_8:
	addq	$416, %rsp                      # imm = 0x1A0
	popq	%rbx
	popq	%r14
	popq	%rbp
	retq
.LBB4_3:
	cmpl	%ebx, 408(%rsp)
	je	.LBB4_6
# %bb.4:
	movq	%rsp, %rax
.LBB4_5:                                # =>This Inner Loop Header: Depth=1
	movq	400(%rax), %rax
	cmpl	%ebx, 408(%rax)
	movq	%rax, %r14
	jne	.LBB4_5
.LBB4_6:
	movq	%r14, %rdi
	movl	$5, %esi
	callq	longjmp
.Lfunc_end4:
	.size	nest, .Lfunc_end4-nest
                                        # -- End function
	.prefalign	4, .Lfunc_end5, nop     # -- Begin function two
	.type	two,@function
two:                                    # @two
# %bb.0:
	pushq	%rax
	movl	$A, %edi
	callq	setjmp
	testl	%eax, %eax
	je	.LBB5_1
# %bb.2:
	popq	%rcx
	retq
.LBB5_1:
	callq	inner
	movl	$-1, %eax
	popq	%rcx
	retq
.Lfunc_end5:
	.size	two, .Lfunc_end5-two
                                        # -- End function
	.prefalign	4, .Lfunc_end6, nop     # -- Begin function again
	.type	again,@function
again:                                  # @again
# %bb.0:
	pushq	%rbx
	subq	$16, %rsp
	movl	$0, 12(%rsp)
	movl	$A, %edi
	callq	setjmp
	movl	%eax, %ebx
	testl	%eax, %eax
	jne	.LBB6_2
# %bb.1:
	movl	$11, %esi
	movl	$1, %edx
	movl	$1, %ecx
	movl	$2, %edi
	callq	deep
.LBB6_2:
	movl	12(%rsp), %eax
	addl	%eax, %eax
                                        # kill: def $eax killed $eax def $rax
	leal	(%rax,%rax,4), %eax
	xorl	%ecx, %ecx
	cmpl	$11, %ebx
	sete	%dl
	movb	%dl, %cl
	orl	%eax, %ecx
	movl	%ecx, 12(%rsp)
	movl	$B, %edi
	callq	setjmp
	testl	%eax, %eax
	je	.LBB6_4
# %bb.3:
	movl	12(%rsp), %ecx
	addl	%ecx, %ecx
                                        # kill: def $ecx killed $ecx def $rcx
	leal	(%rcx,%rcx,4), %ecx
	xorl	%edx, %edx
	cmpl	$12, %eax
	sete	%al
	movb	%al, %dl
	orl	%ecx, %edx
	movl	%edx, 12(%rsp)
	movl	12(%rsp), %eax
	addq	$16, %rsp
	popq	%rbx
	retq
.LBB6_4:
	movl	$12, %edi
	callq	jump_b
.Lfunc_end6:
	.size	again, .Lfunc_end6-again
                                        # -- End function
	.prefalign	4, .Lfunc_end7, nop     # -- Begin function deep
	.type	deep,@function
deep:                                   # @deep
# %bb.0:
	pushq	%r15
	pushq	%r14
	pushq	%rbx
	movq	%rsi, %r14
	testl	%edi, %edi
	je	.LBB7_2
# %bb.1:
	movq	%rcx, %rbx
	movq	%rdx, %r15
	movq	%r14, %rsi
	#APP
	#NO_APP
	leaq	(%rdx,%rdx,2), %rax
	movslq	%edi, %rdx
	decl	%edi
	addq	%rax, %rdx
	xorq	%r15, %rcx
	callq	deep
	imulq	%r15, %rbx
	incl	came_back(%rip)
	#APP
	#NO_APP
	addq	%r14, %rbx
	addq	%r15, %rax
	addq	%rbx, %rax
	popq	%rbx
	popq	%r14
	popq	%r15
	retq
.LBB7_2:
	movl	$A, %edi
	movl	%r14d, %esi
	callq	longjmp
.Lfunc_end7:
	.size	deep, .Lfunc_end7-deep
                                        # -- End function
	.prefalign	4, .Lfunc_end8, nop     # -- Begin function inner
	.type	inner,@function
inner:                                  # @inner
# %bb.0:
	pushq	%rbx
	movl	$B, %edi
	callq	setjmp
	movl	%eax, %ebx
	testl	%eax, %eax
	jne	.LBB8_2
# %bb.1:
	movq	$jump_b, through(%rip)
	movq	through(%rip), %rax
	movl	$3, %edi
	callq	*%rax
.LBB8_2:
	movq	$jump_a, through(%rip)
	movq	through(%rip), %rax
	incl	%ebx
	movslq	%ebx, %rdi
	callq	*%rax
	popq	%rbx
	retq
.Lfunc_end8:
	.size	inner, .Lfunc_end8-inner
                                        # -- End function
	.prefalign	4, .Lfunc_end9, nop     # -- Begin function jump_b
	.type	jump_b,@function
jump_b:                                 # @jump_b
# %bb.0:
	pushq	%rax
	movq	%rdi, %rsi
	movl	$B, %edi
                                        # kill: def $esi killed $esi killed $rsi
	callq	longjmp
.Lfunc_end9:
	.size	jump_b, .Lfunc_end9-jump_b
                                        # -- End function
	.prefalign	4, .Lfunc_end10, nop    # -- Begin function jump_a
	.type	jump_a,@function
jump_a:                                 # @jump_a
# %bb.0:
	pushq	%rax
	movq	%rdi, %rsi
	movl	$A, %edi
                                        # kill: def $esi killed $esi killed $rsi
	callq	longjmp
.Lfunc_end10:
	.size	jump_a, .Lfunc_end10-jump_a
                                        # -- End function
	.type	came_back,@object               # @came_back
	.local	came_back
	.comm	came_back,4,4
	.type	A,@object                       # @A
	.local	A
	.comm	A,400,16
	.type	B,@object                       # @B
	.local	B
	.comm	B,400,16
	.type	through,@object                 # @through
	.local	through
	.comm	through,8,8
