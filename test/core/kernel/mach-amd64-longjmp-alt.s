# mach-longjmp.c's PART 5 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): a stack of the handlers' own (sigaltstack), left by a jump and begun at its top again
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
	pushq	%rbx
	subq	$128, %rsp
	movups	.L__const.main.a+16(%rip), %xmm0
	movaps	%xmm0, 112(%rsp)
	movups	.L__const.main.a(%rip), %xmm0
	movaps	%xmm0, 96(%rsp)
	movups	.L__const.main.b+16(%rip), %xmm0
	movaps	%xmm0, 80(%rsp)
	movups	.L__const.main.b(%rip), %xmm0
	movaps	%xmm0, 64(%rsp)
	movq	.L__const.main.s+16(%rip), %rax
	movq	%rax, 48(%rsp)
	movups	.L__const.main.s(%rip), %xmm0
	movaps	%xmm0, 32(%rsp)
	leaq	8(%rsp), %rsi
	movl	$131, %eax
	xorl	%edi, %edi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	movq	%rax, %rcx
	movl	$1, %eax
	testq	%rcx, %rcx
	jne	.LBB1_7
# %bb.1:
	cmpl	$2, 16(%rsp)
	jne	.LBB1_7
# %bb.2:
	cmpq	$0, 8(%rsp)
	jne	.LBB1_7
# %bb.3:
	cmpq	$0, 24(%rsp)
	jne	.LBB1_7
# %bb.4:
	movq	$100, 48(%rsp)
	leaq	32(%rsp), %rdi
	movl	$131, %eax
	xorl	%esi, %esi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	movq	%rax, %rcx
	movl	$2, %eax
	cmpq	$-12, %rcx
	jne	.LBB1_7
# %bb.5:
	movq	$65536, 48(%rsp)                # imm = 0x10000
	movl	$4, 40(%rsp)
	movl	$131, %eax
	xorl	%esi, %esi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	movq	%rax, %rcx
	movl	$3, %eax
	cmpq	$-22, %rcx
	jne	.LBB1_7
# %bb.6:
	movl	$0, 40(%rsp)
	movl	$131, %eax
	xorl	%esi, %esi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	movq	%rax, %rcx
	movl	$4, %eax
	testq	%rcx, %rcx
	je	.LBB1_8
.LBB1_7:
	addq	$128, %rsp
	popq	%rbx
	retq
.LBB1_8:
	leaq	8(%rsp), %rsi
	movl	$131, %eax
	xorl	%edi, %edi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	testq	%rax, %rax
	jne	.LBB1_36
# %bb.9:
	cmpq	$alt, 8(%rsp)
	jne	.LBB1_36
# %bb.10:
	cmpl	$0, 16(%rsp)
	movl	$4, %eax
	jne	.LBB1_7
# %bb.11:
	cmpq	$65536, 24(%rsp)                # imm = 0x10000
	jne	.LBB1_7
# %bb.12:
	leaq	96(%rsp), %rsi
	movl	$13, %eax
	movl	$10, %edi
	movl	$8, %r10d
	xorl	%edx, %edx
	#APP
	syscall
	#NO_APP
	movq	%rax, %rcx
	movl	$5, %eax
	testq	%rcx, %rcx
	jne	.LBB1_7
# %bb.13:
	leaq	64(%rsp), %rsi
	movl	$13, %eax
	movl	$12, %edi
	xorl	%edx, %edx
	#APP
	syscall
	#NO_APP
	movq	%rax, %rcx
	movl	$5, %eax
	testq	%rcx, %rcx
	jne	.LBB1_7
# %bb.14:
	movl	$10, %edi
	callq	self
	movq	where(%rip), %rbx
	movq	where(%rip), %rcx
	movl	$6, %eax
	cmpq	$alt, %rcx
	jb	.LBB1_7
# %bb.15:
	movq	where(%rip), %rcx
	cmpq	$alt+65536, %rcx
	jae	.LBB1_7
# %bb.16:
	cmpl	$1, seen+8(%rip)
	jne	.LBB1_7
# %bb.17:
	cmpq	$alt, seen(%rip)
	jne	.LBB1_7
# %bb.18:
	movq	set(%rip), %rcx
	cmpq	$-1, %rcx
	jne	.LBB1_7
# %bb.19:
	cmpl	$0, held.1(%rip)
	movl	$7, %eax
	jne	.LBB1_7
# %bb.20:
	cmpq	$alt, held.0(%rip)
	jne	.LBB1_7
# %bb.21:
	cmpq	$65536, held.2(%rip)            # imm = 0x10000
	jne	.LBB1_7
# %bb.22:
	movq	$1, jumps(%rip)
	callq	leave
	movl	%eax, %ecx
	movl	$8, %eax
	cmpl	$10, %ecx
	jne	.LBB1_7
# %bb.23:
	movq	where(%rip), %rcx
	cmpq	%rbx, %rcx
	jne	.LBB1_7
# %bb.24:
	leaq	8(%rsp), %rsi
	movl	$131, %eax
	xorl	%edi, %edi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	testq	%rax, %rax
	jne	.LBB1_37
# %bb.25:
	cmpl	$0, 16(%rsp)
	movl	$9, %eax
	jne	.LBB1_7
# %bb.26:
	callq	leave
	cmpl	$10, %eax
	jne	.LBB1_38
# %bb.27:
	movq	where(%rip), %rax
	cmpq	%rbx, %rax
	movl	$10, %eax
	jne	.LBB1_7
# %bb.28:
	movq	$0, jumps(%rip)
	movl	$12, %edi
	callq	self
	movq	where(%rip), %rcx
	movb	$1, %al
	cmpq	$alt, %rcx
	jb	.LBB1_30
# %bb.29:
	movq	where(%rip), %rax
	cmpq	$alt+65536, %rax
	setae	%al
.LBB1_30:
	testb	%al, %al
	je	.LBB1_40
# %bb.31:
	cmpl	$0, seen+8(%rip)
	jne	.LBB1_40
# %bb.32:
	cmpq	$0, set(%rip)
	movl	$11, %eax
	jne	.LBB1_7
# %bb.33:
	movl	$2, 40(%rsp)
	leaq	32(%rsp), %rdi
	movl	$131, %eax
	xorl	%esi, %esi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	testq	%rax, %rax
	je	.LBB1_41
.LBB1_34:
	movl	$12, %eax
	jmp	.LBB1_7
.LBB1_36:
	movl	$4, %eax
	jmp	.LBB1_7
.LBB1_37:
	movl	$9, %eax
	jmp	.LBB1_7
.LBB1_38:
	movl	$10, %eax
	jmp	.LBB1_7
.LBB1_40:
	movl	$11, %eax
	jmp	.LBB1_7
.LBB1_41:
	leaq	8(%rsp), %rsi
	movl	$131, %eax
	xorl	%edi, %edi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	testq	%rax, %rax
	jne	.LBB1_34
# %bb.42:
	cmpl	$2, 16(%rsp)
	movl	$12, %eax
	jne	.LBB1_7
# %bb.43:
	movl	$10, %edi
	callq	self
	movq	where(%rip), %rax
	movb	$1, %cl
	cmpq	$alt, %rax
	jb	.LBB1_45
# %bb.44:
	movq	where(%rip), %rax
	cmpq	$alt+65536, %rax
	setae	%cl
.LBB1_45:
	xorl	%eax, %eax
	cmpl	$2, seen+8(%rip)
	movl	$13, %edx
	cmovnel	%edx, %eax
	testb	%cl, %cl
	cmovel	%edx, %eax
	jmp	.LBB1_7
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.prefalign	4, .Lfunc_end2, nop     # -- Begin function handler
	.type	handler,@function
handler:                                # @handler
# %bb.0:
	pushq	%rbp
	movq	%rsp, %rbp
	movq	%rdx, %r9
	movl	%edi, %r8d
	movq	%rbp, where(%rip)
	movl	$131, %eax
	movl	$seen, %esi
	xorl	%edi, %edi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	movl	$131, %eax
	movl	$seen, %edi
	xorl	%esi, %esi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	movq	%rax, set(%rip)
	movq	16(%r9), %rax
	movq	%rax, held.0(%rip)
	movl	24(%r9), %eax
	movl	%eax, held.1(%rip)
	movq	32(%r9), %rax
	movq	%rax, held.2(%rip)
	cmpq	$0, jumps(%rip)
	jne	.LBB2_2
# %bb.1:
	popq	%rbp
	retq
.LBB2_2:
	movl	$A, %edi
	movl	%r8d, %esi
	callq	longjmp
.Lfunc_end2:
	.size	handler, .Lfunc_end2-handler
                                        # -- End function
	.prefalign	4, .Lfunc_end3, nop     # -- Begin function self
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
.Lfunc_end3:
	.size	self, .Lfunc_end3-self
                                        # -- End function
	.prefalign	4, .Lfunc_end4, nop     # -- Begin function leave
	.type	leave,@function
leave:                                  # @leave
# %bb.0:
	pushq	%rax
	movl	$A, %edi
	movl	$1, %esi
	callq	sigsetjmp
	testl	%eax, %eax
	je	.LBB4_1
# %bb.2:
	popq	%rcx
	retq
.LBB4_1:
	movl	$10, %edi
	callq	self
	movl	$-1, %eax
	popq	%rcx
	retq
.Lfunc_end4:
	.size	leave, .Lfunc_end4-leave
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

	.type	.L__const.main.b,@object        # @__const.main.b
	.p2align	3, 0x0
.L__const.main.b:
	.quad	handler
	.quad	67108868                        # 0x4000004
	.quad	restorer
	.quad	0                               # 0x0
	.size	.L__const.main.b, 32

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

	.type	where,@object                   # @where
	.local	where
	.comm	where,8,8
	.type	seen,@object                    # @seen
	.local	seen
	.comm	seen,24,8
	.type	set,@object                     # @set
	.local	set
	.comm	set,8,8
	.type	held.0,@object                  # @held.0
	.local	held.0
	.comm	held.0,8,8
	.type	held.1,@object                  # @held.1
	.local	held.1
	.comm	held.1,4,8
	.type	held.2,@object                  # @held.2
	.local	held.2
	.comm	held.2,8,8
	.type	jumps,@object                   # @jumps
	.local	jumps
	.comm	jumps,8,8
	.type	A,@object                       # @A
	.local	A
	.comm	A,400,16
