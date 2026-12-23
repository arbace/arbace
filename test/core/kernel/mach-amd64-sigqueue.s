# mach-signals-1223 (doc/core/SPEC.md §44.10): a real-time signal is queued each time it is sent, with its siginfo, a standard one once; Linux takes
# the thread's own first (tkill's 12), then the process's, the lowest number first, each number in its order. Then three of one number under
# SA_NODEFER: three frames, the last set up runs first. Then rt_sigtimedwait takes them. 64 is the last there is. A size that is not 8 is refused. Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:
	movq	$1, %r14
	movq	$39, %rax
	syscall
	movq	%rax, mypid(%rip)
	movq	$2, %r14
	movq	$64, %rdi
	leaq	one(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$3, %r14
	movq	$10, %rdi
	leaq	one(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$4, %r14
	movq	$12, %rdi
	leaq	one(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$5, %r14
	movq	$34, %rdi
	leaq	one(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$6, %r14
	movq	$0, %rdi
	leaq	set(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$7, %r14
	movq	mypid(%rip), %rdi
	movq	$64, %rsi
	leaq	i1(%rip), %rdx
	movq	$129, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$8, %r14
	movq	mypid(%rip), %rdi
	movq	$34, %rsi
	leaq	i2(%rip), %rdx
	movq	$129, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$9, %r14
	movq	mypid(%rip), %rdi
	movq	$34, %rsi
	leaq	i3(%rip), %rdx
	movq	$129, %rax
	syscall
	cmpq	$0, %rax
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
	movq	$10, %rsi
	movq	$62, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$12, %r14
	movq	mypid(%rip), %rdi
	movq	$10, %rsi
	movq	$62, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$13, %r14
	movq	mypid(%rip), %rdi
	movq	$12, %rsi
	movq	$200, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$14, %r14
	leaq	got(%rip), %rdi
	movq	$8, %rsi
	movq	$127, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$15, %r14
	movq	got(%rip), %rax
	cmpq	set(%rip), %rax
	jne	fail
	movq	$16, %r14
	movq	$1, %rdi
	leaq	set(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$17, %r14
	leaq	got(%rip), %rdi
	movq	$8, %rsi
	movq	$127, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$18, %r14
	movq	got(%rip), %rax
	cmpq	zero(%rip), %rax
	jne	fail
	movq	$19, %r14
	movq	$34, %rdi
	leaq	nodefer(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$20, %r14
	movq	$0, %rdi
	leaq	set(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$21, %r14
	movq	mypid(%rip), %rdi
	movq	$34, %rsi
	leaq	i1(%rip), %rdx
	movq	$129, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$22, %r14
	movq	mypid(%rip), %rdi
	movq	$34, %rsi
	leaq	i2(%rip), %rdx
	movq	$129, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$23, %r14
	movq	mypid(%rip), %rdi
	movq	$34, %rsi
	leaq	i3(%rip), %rdx
	movq	$129, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$24, %r14
	movq	$1, %rdi
	leaq	set(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$25, %r14
	movq	log+0(%rip), %rax
	cmpq	want+0(%rip), %rax
	jne	fail
	movq	$26, %r14
	movq	log+8(%rip), %rax
	cmpq	want+8(%rip), %rax
	jne	fail
	movq	$27, %r14
	movq	log+16(%rip), %rax
	cmpq	want+16(%rip), %rax
	jne	fail
	movq	$28, %r14
	movq	log+24(%rip), %rax
	cmpq	want+24(%rip), %rax
	jne	fail
	movq	$29, %r14
	movq	log+32(%rip), %rax
	cmpq	want+32(%rip), %rax
	jne	fail
	movq	$30, %r14
	movq	log+40(%rip), %rax
	cmpq	want+40(%rip), %rax
	jne	fail
	movq	$31, %r14
	movq	log+48(%rip), %rax
	cmpq	want+48(%rip), %rax
	jne	fail
	movq	$32, %r14
	movq	log+56(%rip), %rax
	cmpq	want+56(%rip), %rax
	jne	fail
	movq	$33, %r14
	movq	log+64(%rip), %rax
	cmpq	want+64(%rip), %rax
	jne	fail
	movq	$34, %r14
	movq	count(%rip), %rax
	cmpq	wantn(%rip), %rax
	jne	fail
	movq	$35, %r14
	movq	$0, %rdi
	leaq	set(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$36, %r14
	movq	mypid(%rip), %rdi
	movq	$64, %rsi
	leaq	i1(%rip), %rdx
	movq	$129, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$37, %r14
	movq	mypid(%rip), %rdi
	movq	$34, %rsi
	leaq	i2(%rip), %rdx
	movq	$129, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$38, %r14
	movq	mypid(%rip), %rdi
	movq	$34, %rsi
	leaq	i3(%rip), %rdx
	movq	$129, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$39, %r14
	leaq	set(%rip), %rdi
	leaq	out(%rip), %rsi
	leaq	zero(%rip), %rdx
	movq	$8, %r10
	movq	$128, %rax
	syscall
	cmpq	$34, %rax
	jne	fail
	movq	$40, %r14
	movq	out+24(%rip), %rax
	cmpq	i2+24(%rip), %rax
	jne	fail
	movq	$41, %r14
	movq	out+16(%rip), %rax
	cmpq	i2+16(%rip), %rax
	jne	fail
	movq	$42, %r14
	leaq	set(%rip), %rdi
	movq	$0, %rsi
	leaq	zero(%rip), %rdx
	movq	$8, %r10
	movq	$128, %rax
	syscall
	cmpq	$34, %rax
	jne	fail
	movq	$43, %r14
	leaq	set(%rip), %rdi
	leaq	out(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$128, %rax
	syscall
	cmpq	$64, %rax
	jne	fail
	movq	$44, %r14
	movq	out+24(%rip), %rax
	cmpq	i1+24(%rip), %rax
	jne	fail
	movq	$45, %r14
	leaq	set(%rip), %rdi
	leaq	out(%rip), %rsi
	leaq	zero(%rip), %rdx
	movq	$8, %r10
	movq	$128, %rax
	syscall
	cmpq	$-11, %rax
	jne	fail
	movq	$46, %r14
	movq	$10, %rdi
	leaq	one(%rip), %rsi
	movq	$0, %rdx
	movq	$4, %r10
	movq	$13, %rax
	syscall
	cmpq	$-22, %rax
	jne	fail
	movq	$47, %r14
	movq	$0, %rdi
	leaq	set(%rip), %rsi
	movq	$0, %rdx
	movq	$4, %r10
	movq	$14, %rax
	syscall
	cmpq	$-22, %rax
	jne	fail
	movq	$48, %r14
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
nodefer:	.quad	handler, 0x44000004, restorer, 0
i1:	.long	0, 0, -1, 0, 77, 0, 1, 0
	.zero	96
i2:	.long	0, 0, -1, 0, 77, 0, 2, 0
	.zero	96
i3:	.long	0, 0, -1, 0, 77, 0, 3, 0
	.zero	96
got:	.quad	0
out:	.zero	128
set:	.quad	0x8000000200000a00
zero:	.quad	0, 0
mypid:	.quad	0
want:
	.quad	0x1000000fa0c
	.quad	0x1000000000a
	.quad	0x2ff22
	.quad	0x3ff22
	.quad	0x10000000022
	.quad	0x1ff40
	.quad	0x3ff22
	.quad	0x2ff22
	.quad	0x1ff22
wantn:	.quad	9
count:	.quad	0
log:	.zero	136
