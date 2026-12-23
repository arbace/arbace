# mach-longjmp.c's PART 2 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.13): a jump into a frame that is gone, which C leaves undefined (the amd64 processor runs on and ends with 3): the core names it
# exit: 3
# stdout: "ok\n"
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
	callq	gone
	movl	%eax, %ecx
	movl	$1, %eax
	testl	%ecx, %ecx
	je	.LBB1_1
# %bb.2:
	popq	%rcx
	retq
.LBB1_1:
	movl	$1, %eax
	movl	$1, %edi
	movl	$.L.str, %esi
	movl	$3, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	movl	$2, %edi
	#APP
	#NO_APP
	callq	other
	addl	$2, %eax
	popq	%rcx
	retq
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.prefalign	4, .Lfunc_end2, nop     # -- Begin function gone
	.type	gone,@function
gone:                                   # @gone
# %bb.0:
	pushq	%rax
	movl	$A, %edi
	callq	setjmp
	popq	%rcx
	retq
.Lfunc_end2:
	.size	gone, .Lfunc_end2-gone
                                        # -- End function
	.prefalign	4, .Lfunc_end3, nop     # -- Begin function other
	.type	other,@function
other:                                  # @other
# %bb.0:
	subq	$72, %rsp
	movl	%edi, %eax
	andl	$7, %eax
	movq	%rdi, (%rsp,%rax,8)
	movq	(%rsp,%rax,8), %rax
	cmpq	$2, %rax
	je	.LBB3_2
# %bb.1:
	movq	(%rsp), %rax
                                        # kill: def $eax killed $eax killed $rax
	addq	$72, %rsp
	retq
.LBB3_2:
	movl	$A, %edi
	movl	$1, %esi
	callq	longjmp
.Lfunc_end3:
	.size	other, .Lfunc_end3-other
                                        # -- End function
	.type	.L.str,@object                  # @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"ok\n"
	.size	.L.str, 4

	.type	A,@object                       # @A
	.local	A
	.comm	A,400,16
