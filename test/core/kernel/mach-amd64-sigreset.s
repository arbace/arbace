# mach-signals-1223 (doc/core/SPEC.md §44.10): SIGUSR2, whose action has SA_RESETHAND, is blocked by SIGUSR1's sa_mask, both pending and unblocked
# together. Linux takes the action when it sets the frame up, once SIGUSR1's handler has returned: both handlers run, and SIGUSR2's action is
# SIG_DFL after, its flags kept. Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:
	movq	$1, %r14
	movq	$39, %rax
	syscall
	movq	%rax, mypid(%rip)
	movq	$2, %r14
	movq	$10, %rdi
	leaq	first(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$3, %r14
	movq	$12, %rdi
	leaq	reset(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$4, %r14
	movq	$0, %rdi
	leaq	set(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$5, %r14
	movq	mypid(%rip), %rdi
	movq	$10, %rsi
	movq	$62, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$6, %r14
	movq	mypid(%rip), %rdi
	movq	$12, %rsi
	movq	$62, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$7, %r14
	movq	$1, %rdi
	leaq	set(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$8, %r14
	movq	log+0(%rip), %rax
	cmpq	want+0(%rip), %rax
	jne	fail
	movq	$9, %r14
	movq	log+8(%rip), %rax
	cmpq	want+8(%rip), %rax
	jne	fail
	movq	$10, %r14
	movq	count(%rip), %rax
	cmpq	wantn(%rip), %rax
	jne	fail
	movq	$11, %r14
	movq	$12, %rdi
	movq	$0, %rsi
	leaq	old(%rip), %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$12, %r14
	movq	old(%rip), %rax
	cmpq	zero(%rip), %rax
	jne	fail
	movq	$13, %r14
	movq	old+8(%rip), %rax
	cmpq	reset+8(%rip), %rax
	jne	fail
	movq	$14, %r14
	movq	$0, %rdi
	movq	$60, %rax
	syscall
fail:	movq	%r14, %rdi
	movq	$60, %rax
	syscall

handler:
	movl	(%rsi), %eax
	movzbl	8(%rsi), %ecx
	shlq	$8, %rcx
	orq	%rcx, %rax
	cmpl	$0, 8(%rsi)
	jge	1f
	movl	24(%rsi), %ecx
	shlq	$16, %rcx
	orq	%rcx, %rax
1:	movl	16(%rsi), %ecx
	cmpq	mypid(%rip), %rcx
	jne	2f
	movq	$1, %rcx
	shlq	$40, %rcx
	orq	%rcx, %rax
2:	movq	count(%rip), %rcx
	leaq	log(%rip), %r8
	movq	%rax, (%r8,%rcx,8)
	addq	$1, %rcx
	movq	%rcx, count(%rip)
	ret

restorer:
	movq	$15, %rax
	syscall

	.data
	.p2align 3
first:	.quad	handler, 0x4000004, restorer, 0x800
reset:	.quad	handler, 0x84000004, restorer, 0
old:	.zero	32
set:	.quad	0xa00
zero:	.quad	0
mypid:	.quad	0
want:
	.quad	0x1000000000a
	.quad	0x1000000000c
wantn:	.quad	2
count:	.quad	0
log:	.zero	80
