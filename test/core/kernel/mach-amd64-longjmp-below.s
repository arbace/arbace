# mach-longjmp.c's PART 4 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): the same where another activation of its function is alive (what a processor does then is its own; none was asked): the core names it
# exit: 139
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
	xorl	%r8d, %r8d
	movl	$1, %eax
	movl	$1, %edi
	movl	$.L.str, %esi
	movl	$3, %edx
	xorl	%r10d, %r10d
	#APP
	syscall
	#NO_APP
	#APP
	#NO_APP
	movl	%r8d, %edi
	jmp	rec                             # TAILCALL
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.prefalign	4, .Lfunc_end2, nop     # -- Begin function rec
	.type	rec,@function
rec:                                    # @rec
# %bb.0:
	pushq	%r14
	pushq	%rbx
	subq	$40, %rsp
	movslq	%edi, %rax
	movl	%eax, %edx
	andl	$3, %edx
	movl	%edx, %r14d
	movq	%rax, (%rsp,%r14,8)
	testl	%eax, %eax
	je	.LBB2_2
# %bb.1:
	movl	%edi, %ebx
	movl	$A, %edi
	callq	setjmp
	movq	(%rsp,%r14,8), %rcx
                                        # kill: def $ecx killed $ecx killed $rcx
	subl	%ebx, %eax
	addl	%ecx, %eax
	addq	$40, %rsp
	popq	%rbx
	popq	%r14
	retq
.LBB2_2:
	movl	$1, %eax
	#APP
	#NO_APP
	movl	%eax, %edi
	callq	rec
	callq	jump
.Lfunc_end2:
	.size	rec, .Lfunc_end2-rec
                                        # -- End function
	.prefalign	4, .Lfunc_end3, nop     # -- Begin function jump
	.type	jump,@function
jump:                                   # @jump
# %bb.0:
	pushq	%rax
	movl	$A, %edi
	movl	$1, %esi
	callq	longjmp
.Lfunc_end3:
	.size	jump, .Lfunc_end3-jump
                                        # -- End function
	.type	.L.str,@object                  # @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"ok\n"
	.size	.L.str, 4

	.type	A,@object                       # @A
	.local	A
	.comm	A,400,16
