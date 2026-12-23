# mach-longjmp.c's PART 7 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): sigsetjmp with the mask, whose own function has returned at the landing, in a program with x87 instructions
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
	subq	$56, %rsp
	movups	.L__const.main.a+16(%rip), %xmm0
	movaps	%xmm0, 32(%rsp)
	movups	.L__const.main.a(%rip), %xmm0
	movaps	%xmm0, 16(%rsp)
	xorl	%eax, %eax
	movl	%eax, %edx
	leaq	16(%rsp), %rsi
	movl	$13, %eax
	movl	$10, %edi
	movl	$8, %r10d
	#APP
	syscall
	#NO_APP
	movl	$1, %ecx
	testq	%rax, %rax
	je	.LBB1_1
.LBB1_6:
	movl	%ecx, %eax
	addq	$56, %rsp
	retq
.LBB1_1:
	movl	$0, 8(%rsp)
	movl	$A, %edi
	movl	$1, %esi
	callq	sigsetjmp
	fldt	sum(%rip)
	fldt	one(%rip)
	faddp	%st, %st(1)
	fstpt	sum(%rip)
	incl	8(%rsp)
	cmpl	$10, %eax
	je	.LBB1_4
# %bb.2:
	movl	$2, %ecx
	testl	%eax, %eax
	jne	.LBB1_6
# %bb.3:
	xorl	%eax, %eax
	movl	%eax, %edx
	movl	$39, %eax
	movq	%rdx, %rdi
	movq	%rdx, %rsi
	movq	%rdx, %r10
	#APP
	syscall
	#NO_APP
	movq	%rax, %rdi
	movl	$62, %eax
	movl	$10, %esi
	#APP
	syscall
	#NO_APP
	movl	$5, %ecx
	jmp	.LBB1_6
.LBB1_4:
	movl	8(%rsp), %eax
	movl	$3, %ecx
	cmpl	$2, %eax
	jne	.LBB1_6
# %bb.5:
	fldt	sum(%rip)
	fldt	one(%rip)
	fxch	%st(1)
	fadd	%st, %st(0)
	faddp	%st, %st(1)
	fnstcw	4(%rsp)
	movzwl	4(%rsp), %eax
	orl	$3072, %eax                     # imm = 0xC00
                                        # kill: def $ax killed $ax killed $eax
	movw	%ax, 6(%rsp)
	fldcw	6(%rsp)
	fistpl	12(%rsp)
	fldcw	4(%rsp)
	xorl	%eax, %eax
	cmpl	$11, 12(%rsp)
	setne	%cl
	movb	%cl, %al
	shll	$2, %eax
	movl	%eax, %ecx
	jmp	.LBB1_6
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.section	.rodata.cst4,"aM",@progbits,4
	.p2align	2, 0x0                          # -- Begin function add_and_leave
.LCPI2_0:
	.long	0x40400000                      # float 3
	.text
	.prefalign	4, .Lfunc_end2, nop
	.type	add_and_leave,@function
add_and_leave:                          # @add_and_leave
# %bb.0:
	pushq	%rax
	fldt	one(%rip)
	fmuls	.LCPI2_0(%rip)
	movl	%edi, %esi
	fldt	sum(%rip)
	faddp	%st, %st(1)
	fstpt	sum(%rip)
	movl	$A, %edi
	callq	longjmp
.Lfunc_end2:
	.size	add_and_leave, .Lfunc_end2-add_and_leave
                                        # -- End function
	.type	.L__const.main.a,@object        # @__const.main.a
	.section	.rodata,"a",@progbits
	.p2align	3, 0x0
.L__const.main.a:
	.quad	add_and_leave
	.quad	67108864                        # 0x4000000
	.quad	restorer
	.quad	0                               # 0x0
	.size	.L__const.main.a, 32

	.type	A,@object                       # @A
	.local	A
	.comm	A,400,16
	.type	sum,@object                     # @sum
	.local	sum
	.comm	sum,16,16
	.type	one,@object                     # @one
	.data
	.p2align	4, 0x0
one:
	.quad	0x8000000000000000              # x86_fp80 1
	.short	0x3fff
	.zero	6
	.size	one, 16

