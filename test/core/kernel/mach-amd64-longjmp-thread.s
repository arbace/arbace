# mach-longjmp.c's PART 6 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): two threads that jump beside one another, each to its own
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
	.type	spawn,@function
spawn:
	movq	%rdx, %r10
	movq	%rsi, %rdx
	movq	%rdi, %rsi
	movl	$3477248, %edi                  # imm = 0x350F00
	xorl	%r8d, %r8d
	movl	$56, %eax
	syscall
	testl	%eax, %eax
	je	.Ltmp1
	retq
.Ltmp1:
	xorl	%ebp, %ebp
	callq	thread
	xorl	%edi, %edi
	movl	$60, %eax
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
	.globl	thread                          # -- Begin function thread
	.prefalign	4, .Lfunc_end1, nop
	.type	thread,@function
thread:                                 # @thread
# %bb.0:
	pushq	%rax
	movl	$B, %edi
	movl	$1, %esi
	callq	turns
	testl	%eax, %eax
	je	.LBB1_2
# %bb.1:
	movl	$-1000, sum+4(%rip)             # imm = 0xFC18
.LBB1_2:
	popq	%rax
	retq
.Lfunc_end1:
	.size	thread, .Lfunc_end1-thread
                                        # -- End function
	.prefalign	4, .Lfunc_end2, nop     # -- Begin function turns
	.type	turns,@function
turns:                                  # @turns
# %bb.0:
	pushq	%rbp
	pushq	%r15
	pushq	%r14
	pushq	%rbx
	pushq	%rax
	movl	%esi, %ebp
	movq	%rdi, %rbx
	movl	$0, 4(%rsp)
	imull	$1000, %esi, %eax               # imm = 0x3E8
	movl	%eax, %r14d
	movq	%r14, %r15
	#APP
	#NO_APP
	callq	setjmp
	testl	%eax, %eax
	je	.LBB2_5
# %bb.1:
	imull	$100, %ebp, %edx
	addl	4(%rsp), %edx
	movl	$-1, %ecx
	cmpl	%edx, %eax
	jne	.LBB2_2
# %bb.3:
	movl	%ecx, %eax
	cmpq	%r14, %r15
	jne	.LBB2_7
# %bb.4:
	movl	%ebp, %eax
                                        # kill: def $rax killed $eax
	incl	sum(,%rax,4)
.LBB2_5:
	movl	4(%rsp), %ecx
	xorl	%eax, %eax
	cmpl	$39, %ecx
                                        # kill: def $ecx killed $ecx def $rcx
	leal	1(%rcx), %ecx
	movl	%ecx, 4(%rsp)
	jg	.LBB2_7
# %bb.6:
	xorl	%r14d, %r14d
	movl	%r14d, %edi
	movl	$24, %eax
	movq	%rdi, %rsi
	movq	%rdi, %rdx
	movq	%rdi, %r10
	#APP
	syscall
	#NO_APP
	movslq	4(%rsp), %rax
	imulq	$1717986919, %rax, %rcx         # imm = 0x66666667
	movl	%eax, %esi
	movq	%rcx, %rax
	shrq	$63, %rcx
                                        # kill: def $ecx killed $ecx killed $rcx
	sarq	$33, %rax
                                        # kill: def $eax killed $eax killed $rax
	addl	%ecx, %eax
                                        # kill: def $eax killed $eax def $rax
	leal	(%rax,%rax,4), %eax
	subl	%eax, %esi
	imull	$100, %ebp, %edx
	addl	4(%rsp), %edx
	movq	%rbx, %rdi
	callq	deep
	movl	%r14d, %eax
	jmp	.LBB2_7
.LBB2_2:
	movl	%ecx, %eax
.LBB2_7:
	addq	$8, %rsp
	popq	%rbx
	popq	%r14
	popq	%r15
	popq	%rbp
	retq
.Lfunc_end2:
	.size	turns, .Lfunc_end2-turns
                                        # -- End function
	.globl	main                            # -- Begin function main
	.prefalign	4, .Lfunc_end3, nop
	.type	main,@function
main:                                   # @main
# %bb.0:
	pushq	%rax
	movl	$1, tid(%rip)
	movl	$stack+65536, %edi
	movl	$tid, %esi
	movl	$tid, %edx
	callq	spawn
	testl	%eax, %eax
	js	.LBB3_1
# %bb.2:
	movl	$A, %edi
	xorl	%esi, %esi
	callq	turns
	movl	%eax, %ecx
	movl	$2, %eax
	testl	%ecx, %ecx
	je	.LBB3_4
.LBB3_7:
	popq	%rcx
	retq
	.p2align	4
.LBB3_3:                                #   in Loop: Header=BB3_4 Depth=1
	movl	$24, %eax
	xorl	%edi, %edi
	xorl	%esi, %esi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
.LBB3_4:                                # =>This Inner Loop Header: Depth=1
	cmpl	$0, tid(%rip)
	jne	.LBB3_3
# %bb.5:
	movl	sum(%rip), %ecx
	movl	$3, %eax
	cmpl	$40, %ecx
	jne	.LBB3_7
# %bb.6:
	movl	sum+4(%rip), %ecx
	xorl	%eax, %eax
	cmpl	$40, %ecx
	setne	%al
	shll	$2, %eax
	popq	%rcx
	retq
.LBB3_1:
	movl	$1, %eax
	popq	%rcx
	retq
.Lfunc_end3:
	.size	main, .Lfunc_end3-main
                                        # -- End function
	.prefalign	4, .Lfunc_end4, nop     # -- Begin function deep
	.type	deep,@function
deep:                                   # @deep
# %bb.0:
	subq	$24, %rsp
	movslq	%esi, %rax
	imulq	$1431655766, %rax, %rcx         # imm = 0x55555556
	movq	%rcx, %r8
	shrq	$63, %r8
	shrq	$32, %rcx
	addl	%r8d, %ecx
	leal	(%rcx,%rcx,2), %ecx
	movl	%eax, %r8d
	subl	%ecx, %r8d
	movslq	%r8d, %rcx
	movq	%rax, (%rsp,%rcx,8)
	testl	%eax, %eax
	je	.LBB4_2
# %bb.1:
	decl	%esi
	callq	deep
	movl	$-1, sum(%rip)
	incq	(%rsp)
	addq	$24, %rsp
	retq
.LBB4_2:
	movl	$24, %eax
	movq	%rdi, %r8
	xorl	%edi, %edi
	xorl	%esi, %esi
	movl	%edx, %r9d
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	movq	%r8, %rdi
	movl	%r9d, %esi
	callq	longjmp
.Lfunc_end4:
	.size	deep, .Lfunc_end4-deep
                                        # -- End function
	.type	B,@object                       # @B
	.local	B
	.comm	B,400,16
	.type	sum,@object                     # @sum
	.local	sum
	.comm	sum,8,4
	.type	tid,@object                     # @tid
	.local	tid
	.comm	tid,4,4
	.type	stack,@object                   # @stack
	.local	stack
	.comm	stack,65536,16
	.type	A,@object                       # @A
	.local	A
	.comm	A,400,16
