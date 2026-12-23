# mach-longjmp.c's PART 8 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): the handlers' stack an array of main's frame, one function's activations on both stacks, a jump from the one to the other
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
	subq	$65600, %rsp                    # imm = 0x10040
	movups	.L__const.main.a+16(%rip), %xmm0
	movaps	%xmm0, 48(%rsp)
	movups	.L__const.main.a(%rip), %xmm0
	movaps	%xmm0, 32(%rsp)
	leaq	64(%rsp), %rax
	movq	%rax, 8(%rsp)
	movq	$0, 16(%rsp)
	movq	$65536, 24(%rsp)                # imm = 0x10000
	movq	$0, (%rsp)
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
	jne	.LBB1_8
# %bb.1:
	leaq	8(%rsp), %rdi
	movl	$131, %eax
	xorl	%esi, %esi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	testq	%rax, %rax
	jne	.LBB1_8
# %bb.2:
	movl	$5, %edi
	xorl	%esi, %esi
	callq	plain
	movl	$2, %r8d
	cmpl	$4, %eax
	jne	.LBB1_8
# %bb.3:
	movl	stayed(%rip), %eax
	movl	$3, %r8d
	cmpl	$6, %eax
	jne	.LBB1_8
# %bb.4:
	movq	%rsp, %rsi
	movl	$14, %eax
	movl	$2, %edi
	movl	$8, %r10d
	xorl	%edx, %edx
	#APP
	syscall
	#NO_APP
	movl	$4, %r8d
	testq	%rax, %rax
	jne	.LBB1_8
# %bb.5:
	movl	$1, saves(%rip)
	movl	$0, stayed(%rip)
	movl	$5, %edi
	xorl	%esi, %esi
	callq	masked
	movl	$5, %r8d
	cmpl	$5, %eax
	jne	.LBB1_8
# %bb.6:
	movl	stayed(%rip), %eax
	movl	$6, %r8d
	cmpl	$6, %eax
	jne	.LBB1_8
# %bb.7:
	xorl	%ebx, %ebx
	movl	$6, %edi
	xorl	%esi, %esi
	callq	masked
	cmpl	$5, %eax
	movl	$7, %r8d
	cmovel	%ebx, %r8d
.LBB1_8:
	movl	%r8d, %eax
	addq	$65600, %rsp                    # imm = 0x10040
	popq	%rbx
	retq
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.prefalign	4, .Lfunc_end2, nop     # -- Begin function handler
	.type	handler,@function
handler:                                # @handler
# %bb.0:
	pushq	%rax
	callq	inner
	movl	%eax, stayed(%rip)
	cmpl	$0, saves(%rip)
	je	.LBB2_2
# %bb.1:
	movl	$8, %edi
	movl	$1, %esi
	popq	%rax
	jmp	masked                          # TAILCALL
.LBB2_2:
	movl	$8, %edi
	movl	$1, %esi
	popq	%rax
	jmp	plain                           # TAILCALL
.Lfunc_end2:
	.size	handler, .Lfunc_end2-handler
                                        # -- End function
	.prefalign	4, .Lfunc_end3, nop     # -- Begin function plain
	.type	plain,@function
plain:                                  # @plain
# %bb.0:
	pushq	%r15
	pushq	%r14
	pushq	%rbx
	movl	%esi, %ebx
	leaq	(%rdi,%rdi,4), %rax
	leaq	(%rdi,%rax,2), %r14
	movq	%r14, %r15
	#APP
	#NO_APP
	testl	%esi, %esi
	movl	$A, %eax
	movl	$B, %edi
	cmoveq	%rax, %rdi
	callq	setjmp
	testl	%eax, %eax
	je	.LBB3_1
# %bb.3:
	cmpq	%r14, %r15
	movl	$-2, %ecx
	cmovel	%eax, %ecx
	movl	%ecx, %eax
	jmp	.LBB3_4
.LBB3_1:
	testl	%ebx, %ebx
	jne	.LBB3_5
# %bb.2:
	callq	self
	movl	$-1, %eax
.LBB3_4:
	popq	%rbx
	popq	%r14
	popq	%r15
	retq
.LBB3_5:
	movl	$A, %edi
	movl	$4, %esi
	callq	longjmp
.Lfunc_end3:
	.size	plain, .Lfunc_end3-plain
                                        # -- End function
	.prefalign	4, .Lfunc_end4, nop     # -- Begin function masked
	.type	masked,@function
masked:                                 # @masked
# %bb.0:
	pushq	%r15
	pushq	%r14
	pushq	%rbx
	movl	%esi, %ebx
	leaq	(%rdi,%rdi,2), %rax
	leaq	(%rdi,%rax,4), %r14
	movq	%r14, %r15
	#APP
	#NO_APP
	testl	%esi, %esi
	movl	$A, %eax
	movl	$B, %edi
	cmoveq	%rax, %rdi
	movl	$1, %esi
	callq	sigsetjmp
	testl	%eax, %eax
	je	.LBB4_1
# %bb.3:
	cmpq	%r14, %r15
	movl	$-2, %ecx
	cmovel	%eax, %ecx
	movl	%ecx, %eax
	jmp	.LBB4_4
.LBB4_1:
	testl	%ebx, %ebx
	jne	.LBB4_5
# %bb.2:
	callq	self
	movl	$-1, %eax
.LBB4_4:
	popq	%rbx
	popq	%r14
	popq	%r15
	retq
.LBB4_5:
	movl	$A, %edi
	movl	$5, %esi
	callq	longjmp
.Lfunc_end4:
	.size	masked, .Lfunc_end4-masked
                                        # -- End function
	.prefalign	4, .Lfunc_end5, nop     # -- Begin function inner
	.type	inner,@function
inner:                                  # @inner
# %bb.0:
	pushq	%rbx
	movl	$21, %ebx
	#APP
	#NO_APP
	movl	$B, %edi
	callq	setjmp
	testl	%eax, %eax
	je	.LBB5_2
# %bb.1:
	cmpq	$21, %rbx
	movl	$-2, %ecx
	cmovel	%eax, %ecx
	movl	%ecx, %eax
	popq	%rbx
	retq
.LBB5_2:
	movl	$B, %edi
	movl	$6, %esi
	callq	longjmp
.Lfunc_end5:
	.size	inner, .Lfunc_end5-inner
                                        # -- End function
	.prefalign	4, .Lfunc_end6, nop     # -- Begin function self
	.type	self,@function
self:                                   # @self
# %bb.0:
	movl	$39, %eax
	xorl	%edi, %edi
	xorl	%esi, %esi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	movq	%rax, %rdi
	movl	$62, %eax
	movl	$10, %esi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	retq
.Lfunc_end6:
	.size	self, .Lfunc_end6-self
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

	.type	stayed,@object                  # @stayed
	.local	stayed
	.comm	stayed,4,4
	.type	saves,@object                   # @saves
	.local	saves
	.comm	saves,4,4
	.type	B,@object                       # @B
	.local	B
	.comm	B,400,16
	.type	A,@object                       # @A
	.local	A
	.comm	A,400,16
