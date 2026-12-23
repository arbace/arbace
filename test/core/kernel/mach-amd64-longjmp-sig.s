# mach-longjmp.c's PART 3 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.13): siglongjmp out of a handler, the mask saved and not, and of two signals of one call's end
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
	subq	$104, %rsp
	movups	.L__const.main.a+16(%rip), %xmm0
	movaps	%xmm0, 80(%rsp)
	movups	.L__const.main.a(%rip), %xmm0
	movaps	%xmm0, 64(%rsp)
	movups	.L__const.main.b+16(%rip), %xmm0
	movaps	%xmm0, 48(%rsp)
	movups	.L__const.main.b(%rip), %xmm0
	movaps	%xmm0, 32(%rsp)
	movq	$2560, 24(%rsp)                 # imm = 0xA00
	movq	$0, 16(%rsp)
	xorl	%eax, %eax
	movl	%eax, %edx
	leaq	64(%rsp), %rsi
	movl	$13, %eax
	movl	$10, %edi
	movl	$8, %r10d
	#APP
	syscall
	#NO_APP
	movl	$1, %r8d
	testq	%rax, %rax
	je	.LBB1_2
.LBB1_15:
	movl	%r8d, %ecx
	jmp	.LBB1_16
.LBB1_2:
	xorl	%eax, %eax
	movl	%eax, %edx
	leaq	32(%rsp), %rsi
	movl	$13, %eax
	movl	$12, %edi
	#APP
	syscall
	#NO_APP
	movl	%r8d, %ecx
	testq	%rax, %rax
	jne	.LBB1_16
# %bb.3:
	movl	$5, %esi
	movl	$1, %edi
	callq	out
	movl	$2, %ecx
	cmpl	$10, %eax
	jne	.LBB1_16
# %bb.4:
	movl	ran(%rip), %eax
	cmpl	$1, %eax
	jne	.LBB1_16
# %bb.5:
	movq	$0, 8(%rsp)
	xorl	%eax, %eax
	movl	%eax, %edi
	leaq	8(%rsp), %rdx
	movl	$14, %eax
	movl	$8, %r10d
	movq	%rdi, %rsi
	#APP
	syscall
	#NO_APP
	cmpq	$0, 8(%rsp)
	movl	$3, %ecx
	je	.LBB1_6
.LBB1_16:
	movl	%ecx, %eax
	addq	$104, %rsp
	retq
.LBB1_6:
	movl	$6, %esi
	movl	$1, %edi
	callq	out
	movl	$4, %r8d
	cmpl	$10, %eax
	jne	.LBB1_15
# %bb.7:
	movl	ran(%rip), %eax
	cmpl	$2, %eax
	jne	.LBB1_15
# %bb.8:
	movq	$0, 8(%rsp)
	xorl	%eax, %eax
	movl	%eax, %edi
	leaq	8(%rsp), %rdx
	movl	$14, %eax
	movl	$8, %r10d
	movq	%rdi, %rsi
	#APP
	syscall
	#NO_APP
	cmpq	$0, 8(%rsp)
	movl	%r8d, %ecx
	jne	.LBB1_16
# %bb.9:
	movl	$7, %esi
	xorl	%edi, %edi
	callq	out
	movl	$5, %ecx
	cmpl	$10, %eax
	jne	.LBB1_16
# %bb.10:
	movl	ran(%rip), %eax
	cmpl	$3, %eax
	jne	.LBB1_16
# %bb.11:
	movq	$0, 8(%rsp)
	xorl	%eax, %eax
	movl	%eax, %edi
	leaq	8(%rsp), %rdx
	movl	$14, %eax
	movl	$8, %r10d
	movq	%rdi, %rsi
	#APP
	syscall
	#NO_APP
	movl	$6, %ecx
	cmpq	$512, 8(%rsp)                   # imm = 0x200
	jne	.LBB1_16
# %bb.12:
	xorl	%eax, %eax
	movl	%eax, %edx
	leaq	16(%rsp), %rsi
	movl	$14, %eax
	movl	$2, %edi
	#APP
	syscall
	#NO_APP
	movl	$7, %r8d
	testq	%rax, %rax
	jne	.LBB1_15
# %bb.17:
	movq	$0, 8(%rsp)
	xorl	%eax, %eax
	movl	%eax, %edi
	leaq	8(%rsp), %rdx
	movl	$14, %eax
	movq	%rdi, %rsi
	#APP
	syscall
	#NO_APP
	cmpq	$0, 8(%rsp)
	movl	%r8d, %ecx
	jne	.LBB1_16
# %bb.18:
	movl	$12, %edi
	callq	self
	movl	second(%rip), %eax
	movl	$8, %ecx
	cmpl	$1, %eax
	jne	.LBB1_16
# %bb.19:
	xorl	%eax, %eax
	movl	%eax, %edx
	leaq	24(%rsp), %rsi
	movl	$14, %eax
	movl	$2, %edi
	movl	$8, %r10d
	#APP
	syscall
	#NO_APP
	movl	$9, %ecx
	testq	%rax, %rax
	jne	.LBB1_16
# %bb.20:
	movl	$10, %edi
	callq	self
	movl	$12, %edi
	callq	self
	movl	$A, %edi
	movl	$1, %esi
	callq	sigsetjmp
	movl	$11, %r8d
	cmpl	$10, %eax
	je	.LBB1_23
# %bb.21:
	movl	%r8d, %ecx
	testl	%eax, %eax
	jne	.LBB1_16
# %bb.22:
	xorl	%eax, %eax
	movl	%eax, %edx
	leaq	16(%rsp), %rsi
	movl	$14, %eax
	movl	$2, %edi
	movl	$8, %r10d
	#APP
	syscall
	#NO_APP
	movl	$10, %ecx
	jmp	.LBB1_16
.LBB1_23:
	movl	ran(%rip), %eax
	cmpl	$4, %eax
	jne	.LBB1_15
# %bb.24:
	movl	second(%rip), %eax
	cmpl	$2, %eax
	jne	.LBB1_15
# %bb.25:
	movq	$0, 8(%rsp)
	xorl	%eax, %eax
	movl	%eax, %edi
	leaq	8(%rsp), %rdx
	movl	$14, %eax
	movl	$8, %r10d
	movq	%rdi, %rsi
	#APP
	syscall
	#NO_APP
	movq	8(%rsp), %rax
	movl	%r8d, %ecx
	cmpq	24(%rsp), %rax
	jne	.LBB1_16
# %bb.26:
	movq	$on_usr2, 64(%rsp)
	movq	$on_usr1, 32(%rsp)
	xorl	%eax, %eax
	movl	%eax, %edx
	leaq	64(%rsp), %rsi
	movl	$13, %eax
	movl	$10, %edi
	#APP
	syscall
	#NO_APP
	movl	$12, %r8d
	testq	%rax, %rax
	jne	.LBB1_15
# %bb.30:
	xorl	%eax, %eax
	movl	%eax, %edx
	leaq	32(%rsp), %rsi
	movl	$13, %eax
	movl	$12, %edi
	#APP
	syscall
	#NO_APP
	movl	%r8d, %ecx
	testq	%rax, %rax
	jne	.LBB1_16
# %bb.31:
	movl	$10, %edi
	callq	self
	movl	$12, %edi
	callq	self
	movl	$A, %edi
	movl	$1, %esi
	callq	sigsetjmp
	movl	$14, %r8d
	cmpl	$12, %eax
	je	.LBB1_34
# %bb.32:
	movl	%r8d, %ecx
	testl	%eax, %eax
	jne	.LBB1_16
# %bb.33:
	xorl	%eax, %eax
	movl	%eax, %edx
	leaq	16(%rsp), %rsi
	movl	$14, %eax
	movl	$2, %edi
	movl	$8, %r10d
	#APP
	syscall
	#NO_APP
	movl	$13, %ecx
	jmp	.LBB1_16
.LBB1_34:
	movl	ran(%rip), %eax
	cmpl	$5, %eax
	jne	.LBB1_15
# %bb.35:
	movl	second(%rip), %eax
	cmpl	$2, %eax
	jne	.LBB1_15
# %bb.36:
	movq	$0, 8(%rsp)
	xorl	%eax, %eax
	movl	%eax, %edi
	leaq	8(%rsp), %rdx
	movl	$14, %eax
	movl	$8, %r10d
	movq	%rdi, %rsi
	#APP
	syscall
	#NO_APP
	movq	8(%rsp), %rax
	movl	%r8d, %ecx
	cmpq	24(%rsp), %rax
	jne	.LBB1_16
# %bb.37:
	xorl	%eax, %eax
	movl	%eax, %edx
	leaq	16(%rsp), %rsi
	movl	$14, %eax
	movl	$2, %edi
	#APP
	syscall
	#NO_APP
	movl	$15, %ecx
	testq	%rax, %rax
	jne	.LBB1_16
# %bb.38:
	movl	second(%rip), %eax
	cmpl	$2, %eax
	jne	.LBB1_16
# %bb.39:
	movl	$10, %edi
	callq	self
	movl	second(%rip), %eax
	xorl	%ecx, %ecx
	cmpl	$3, %eax
	setne	%al
	movb	%al, %cl
	shll	$4, %ecx
	jmp	.LBB1_16
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.prefalign	4, .Lfunc_end2, nop     # -- Begin function on_usr1
	.type	on_usr1,@function
on_usr1:                                # @on_usr1
# %bb.0:
	pushq	%rax
	callq	leave
.Lfunc_end2:
	.size	on_usr1, .Lfunc_end2-on_usr1
                                        # -- End function
	.prefalign	4, .Lfunc_end3, nop     # -- Begin function on_usr2
	.type	on_usr2,@function
on_usr2:                                # @on_usr2
# %bb.0:
	incl	second(%rip)
	retq
.Lfunc_end3:
	.size	on_usr2, .Lfunc_end3-on_usr2
                                        # -- End function
	.prefalign	4, .Lfunc_end4, nop     # -- Begin function out
	.type	out,@function
out:                                    # @out
# %bb.0:
	pushq	%r14
	pushq	%rbx
	pushq	%rax
	movl	%edi, %eax
	leaq	(%rsi,%rsi,2), %rbx
	movq	%rbx, %r14
	#APP
	#NO_APP
	movl	$A, %edi
	movl	%eax, %esi
	callq	sigsetjmp
	testl	%eax, %eax
	je	.LBB4_1
# %bb.2:
	cmpq	%rbx, %r14
	movl	$-2, %ecx
	cmovel	%eax, %ecx
	movl	%ecx, %eax
	jmp	.LBB4_3
.LBB4_1:
	movl	$10, %edi
	callq	self
	movl	$-1, %eax
.LBB4_3:
	addq	$8, %rsp
	popq	%rbx
	popq	%r14
	retq
.Lfunc_end4:
	.size	out, .Lfunc_end4-out
                                        # -- End function
	.prefalign	4, .Lfunc_end5, nop     # -- Begin function self
	.type	self,@function
self:                                   # @self
# %bb.0:
	movl	%edi, %r8d
	movl	$39, %eax
	xorl	%edi, %edi
	xorl	%esi, %esi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	movq	%rax, %rdi
	movl	%r8d, %esi
	movl	$62, %eax
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	retq
.Lfunc_end5:
	.size	self, .Lfunc_end5-self
                                        # -- End function
	.prefalign	4, .Lfunc_end6, nop     # -- Begin function leave
	.type	leave,@function
leave:                                  # @leave
# %bb.0:
	pushq	%rax
	movl	%edi, %esi
	incl	ran(%rip)
	movl	$A, %edi
	callq	longjmp
.Lfunc_end6:
	.size	leave, .Lfunc_end6-leave
                                        # -- End function
	.type	.L__const.main.a,@object        # @__const.main.a
	.section	.rodata,"a",@progbits
	.p2align	3, 0x0
.L__const.main.a:
	.quad	on_usr1
	.quad	67108864                        # 0x4000000
	.quad	restorer
	.quad	0                               # 0x0
	.size	.L__const.main.a, 32

	.type	.L__const.main.b,@object        # @__const.main.b
	.p2align	3, 0x0
.L__const.main.b:
	.quad	on_usr2
	.quad	67108864                        # 0x4000000
	.quad	restorer
	.quad	0                               # 0x0
	.size	.L__const.main.b, 32

	.type	ran,@object                     # @ran
	.local	ran
	.comm	ran,4,4
	.type	second,@object                  # @second
	.local	second
	.comm	second,4,4
	.type	A,@object                       # @A
	.local	A
	.comm	A,400,16
