# mach-signals-1223 (doc/core/SPEC.md §44.10): RLIMIT_SIGPENDING at 0. A real-time signal with a siginfo is refused (EAGAIN: rt_sigqueueinfo, tkill);
# kill's arrives, once however often, without its siginfo; a standard one by tkill arrives without it, by kill with it (__send_signal_locked).
# Exit 0, or the failing step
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
	leaq	one(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$3, %r14
	movq	$12, %rdi
	leaq	one(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$4, %r14
	movq	$34, %rdi
	leaq	one(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$5, %r14
	movq	$0, %rdi
	leaq	set(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$6, %r14
	movq	$0, %rdi
	movq	$11, %rsi
	movq	$0, %rdx
	leaq	lim(%rip), %r10
	movq	$302, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	zero(%rip), %rax
	movq	%rax, lim(%rip)
	movq	$7, %r14
	movq	$0, %rdi
	movq	$11, %rsi
	leaq	lim(%rip), %rdx
	movq	$0, %r10
	movq	$302, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$8, %r14
	movq	mypid(%rip), %rdi
	movq	$34, %rsi
	leaq	i1(%rip), %rdx
	movq	$129, %rax
	syscall
	cmpq	$-11, %rax
	jne	fail
	movq	$9, %r14
	movq	mypid(%rip), %rdi
	movq	$34, %rsi
	movq	$200, %rax
	syscall
	cmpq	$-11, %rax
	jne	fail
	movq	$10, %r14
	movq	mypid(%rip), %rdi
	movq	$34, %rsi
	movq	$62, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$11, %r14
	movq	mypid(%rip), %rdi
	movq	$34, %rsi
	movq	$62, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$12, %r14
	movq	mypid(%rip), %rdi
	movq	$12, %rsi
	movq	$200, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$13, %r14
	movq	mypid(%rip), %rdi
	movq	$10, %rsi
	movq	$62, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$14, %r14
	movq	mypid(%rip), %rdi
	movq	$10, %rsi
	leaq	i1(%rip), %rdx
	movq	$129, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$15, %r14
	movq	$1, %rdi
	leaq	set(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$16, %r14
	movq	log+0(%rip), %rax
	cmpq	want+0(%rip), %rax
	jne	fail
	movq	$17, %r14
	movq	log+8(%rip), %rax
	cmpq	want+8(%rip), %rax
	jne	fail
	movq	$18, %r14
	movq	log+16(%rip), %rax
	cmpq	want+16(%rip), %rax
	jne	fail
	movq	$19, %r14
	movq	count(%rip), %rax
	cmpq	wantn(%rip), %rax
	jne	fail
	movq	$20, %r14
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
one:	.quad	handler, 0x4000004, restorer, -1
i1:	.long	0, 0, -1, 0, 77, 0, 1, 0
	.zero	96
lim:	.zero	16
set:	.quad	0x8000000200000a00
zero:	.quad	0
mypid:	.quad	0
want:
	.quad	0xc
	.quad	0x1000000000a
	.quad	0x22
wantn:	.quad	3
count:	.quad	0
log:	.zero	88
