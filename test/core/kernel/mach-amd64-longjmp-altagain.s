# mach-longjmp.c's PART 10 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): one setjmp call that filled two buffers in one activation at two stack pointers, and a jump by the older: a limit, which the core names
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
	subq	$72, %rsp
	movups	.L__const.main.a+16(%rip), %xmm0
	movaps	%xmm0, 48(%rsp)
	movups	.L__const.main.a(%rip), %xmm0
	movaps	%xmm0, 32(%rsp)
	movq	.L__const.main.s+16(%rip), %rax
	movq	%rax, 16(%rsp)
	movups	.L__const.main.s(%rip), %xmm0
	movaps	%xmm0, (%rsp)
	leaq	32(%rsp), %rsi
	movl	$13, %eax
	movl	$10, %edi
	movl	$8, %r10d
	xorl	%edx, %edx
	#APP
	syscall
	#NO_APP
	movl	$1, %r8d
	testq	%rax, %rax
	jne	.LBB1_6
# %bb.1:
	movq	%rsp, %rdi
	movl	$131, %eax
	xorl	%esi, %esi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	testq	%rax, %rax
	jne	.LBB1_6
# %bb.2:
	callq	twice
	movq	main.two+48(%rip), %rcx
	cmpq	main.two+448(%rip), %rcx
	jne	.LBB1_5
# %bb.3:
	movq	main.two+96(%rip), %rcx
	cmpq	main.two+496(%rip), %rcx
	jne	.LBB1_5
# %bb.4:
	movq	main.two+104(%rip), %rcx
	movl	$7, %r8d
	cmpq	main.two+504(%rip), %rcx
	je	.LBB1_6
.LBB1_5:
	xorl	%r8d, %r8d
	cmpl	$5, %eax
	setne	%r8b
	shll	$3, %r8d
.LBB1_6:
	movl	%r8d, %eax
	addq	$72, %rsp
	retq
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.prefalign	4, .Lfunc_end2, nop     # -- Begin function handler
	.type	handler,@function
handler:                                # @handler
# %bb.0:
	retq
.Lfunc_end2:
	.size	handler, .Lfunc_end2-handler
                                        # -- End function
	.prefalign	4, .Lfunc_end3, nop     # -- Begin function twice
	.type	twice,@function
twice:                                  # @twice
# %bb.0:
	pushq	%rbp
	movq	%rsp, %rbp
	pushq	%rbx
	pushq	%rax
	movl	$0, -12(%rbp)
	movl	$64, %ebx
	.p2align	4
.LBB3_1:                                # =>This Inner Loop Header: Depth=1
	movl	-12(%rbp), %eax
	cmpl	$1, %eax
	jg	.LBB3_4
# %bb.2:                                #   in Loop: Header=BB3_1 Depth=1
	movq	%rbx, %rax
	#APP
	#NO_APP
	movq	%rsp, %rcx
	addq	$15, %rax
	andq	$-16, %rax
	movq	%rcx, %rdx
	subq	%rax, %rdx
	movq	%rdx, %rsp
	negq	%rax
	movl	-12(%rbp), %esi
                                        # kill: def $sil killed $sil killed $esi
	movb	%sil, (%rcx,%rax)
	#APP
	#NO_APP
	movslq	-12(%rbp), %rax
	imulq	$400, %rax, %rcx                # imm = 0x190
                                        # kill: def $eax killed $eax killed $rax
                                        # kill: def $eax killed $eax def $rax
	incl	%eax
	movl	%eax, -12(%rbp)
	leaq	main.two(%rcx), %rdi
	callq	setjmp
	testl	%eax, %eax
	je	.LBB3_1
# %bb.3:
	movl	-12(%rbp), %eax
	leaq	-8(%rbp), %rsp
	popq	%rbx
	popq	%rbp
	retq
.LBB3_4:
	movl	$5, -12(%rbp)
	movl	$main.two, %edi
	movl	$1, %esi
	callq	longjmp
.Lfunc_end3:
	.size	twice, .Lfunc_end3-twice
                                        # -- End function
	.type	.L__const.main.a,@object        # @__const.main.a
	.section	.rodata,"a",@progbits
	.p2align	3, 0x0
.L__const.main.a:
	.quad	handler
	.quad	201326596                       # 0xc000004
	.quad	restorer
	.quad	0                               # 0x0
	.size	.L__const.main.a, 32

	.type	alt,@object                     # @alt
	.local	alt
	.comm	alt,65536,16
	.type	.L__const.main.s,@object        # @__const.main.s
	.p2align	3, 0x0
.L__const.main.s:
	.quad	alt
	.long	0                               # 0x0
	.zero	4
	.quad	65536                           # 0x10000
	.size	.L__const.main.s, 24

	.type	main.two,@object                # @main.two
	.local	main.two
	.comm	main.two,800,16
