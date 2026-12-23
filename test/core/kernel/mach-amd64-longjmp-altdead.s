# mach-longjmp.c's PART 9 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): the same array, and a jump to a landing that a handler left behind there: the core names it
# exit: 3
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
	xorl	%edi, %edi
	jmp	both                            # TAILCALL
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.prefalign	4, .Lfunc_end2, nop     # -- Begin function both
	.type	both,@function
both:                                   # @both
# %bb.0:
	pushq	%rbp
	movq	%rsp, %rbp
	subq	$64, %rsp
	testl	%edi, %edi
	movl	$65536, %eax                    # imm = 0x10000
	movl	$16, %ecx
	cmoveq	%rax, %rcx
	#APP
	#NO_APP
	addq	$15, %rcx
	andq	$-16, %rcx
	movq	%rsp, %rax
	subq	%rcx, %rax
	movq	%rax, %rsp
	testl	%edi, %edi
	je	.LBB2_1
# %bb.5:
	movl	$A, %edi
	callq	setjmp
	testl	%eax, %eax
	je	.LBB2_6
# %bb.7:
	xorl	%eax, %eax
	movl	%eax, %edx
	movl	$231, %eax
	movl	$3, %edi
	movq	%rdx, %rsi
	movq	%rdx, %r10
	#APP
	syscall
	#NO_APP
	movl	$4, %eax
	jmp	.LBB2_8
.LBB2_1:
	movups	.L__const.both.a+16(%rip), %xmm0
	movaps	%xmm0, -48(%rbp)
	movups	.L__const.both.a(%rip), %xmm0
	movaps	%xmm0, -64(%rbp)
	movq	%rax, -24(%rbp)
	movq	$0, -16(%rbp)
	movq	$65536, -8(%rbp)                # imm = 0x10000
	xorl	%eax, %eax
	movl	%eax, %edx
	leaq	-64(%rbp), %rsi
	movl	$13, %eax
	movl	$10, %edi
	movl	$8, %r10d
	#APP
	syscall
	#NO_APP
	testq	%rax, %rax
	jne	.LBB2_3
# %bb.2:
	xorl	%eax, %eax
	movl	%eax, %edx
	leaq	-24(%rbp), %rdi
	movl	$131, %eax
	movq	%rdx, %rsi
	movq	%rdx, %r10
	#APP
	syscall
	#NO_APP
	testq	%rax, %rax
	je	.LBB2_4
.LBB2_3:
	movl	$1, %eax
	jmp	.LBB2_8
.LBB2_6:
	xorl	%eax, %eax
.LBB2_8:
	movq	%rbp, %rsp
	popq	%rbp
	retq
.LBB2_4:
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
	movl	$A, %edi
	movl	$1, %esi
	callq	longjmp
.Lfunc_end2:
	.size	both, .Lfunc_end2-both
                                        # -- End function
	.prefalign	4, .Lfunc_end3, nop     # -- Begin function handler
	.type	handler,@function
handler:                                # @handler
# %bb.0:
	movl	$1, %edi
	jmp	both                            # TAILCALL
.Lfunc_end3:
	.size	handler, .Lfunc_end3-handler
                                        # -- End function
	.type	.L__const.both.a,@object        # @__const.both.a
	.section	.rodata,"a",@progbits
	.p2align	3, 0x0
.L__const.both.a:
	.quad	handler
	.quad	201326596                       # 0xc000004
	.quad	restorer
	.quad	0                               # 0x0
	.size	.L__const.both.a, 32

	.type	A,@object                       # @A
	.local	A
	.comm	A,400,16
