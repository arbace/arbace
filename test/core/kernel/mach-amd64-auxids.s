# c-silent-2-1223 (doc/core/SPEC.md §44.12): the auxiliary vector's AT_UID, AT_EUID, AT_GID and AT_EGID are what getuid, geteuid, getgid and
# getegid answer, and AT_SECURE whether an effective one differs. They were 0, whoever ran it, so the row failed for any user but root
# (unshare -U shows it to root). Lowered with Linux's start (the table's :linux-start). The exit's bits: 1 the uid, 2 the euid, 4 the gid, 8 the
# egid, 16 AT_SECURE; 32 one of the five not in the vector.
# exit: 0
	.text
	.globl	_start
_start:	movq	(%rsp), %rcx
	leaq	16(%rsp,%rcx,8), %rbx
1:	movq	(%rbx), %rax
	addq	$8, %rbx
	testq	%rax, %rax
	jnz	1b
	movq	$-1, %r12
	movq	%r12, %r13
	movq	%r12, %r14
	movq	%r12, %r15
	movq	%r12, %rbp
next:	movq	(%rbx), %rax
	movq	8(%rbx), %rdx
	addq	$16, %rbx
	testq	%rax, %rax
	jz	ask
	cmpq	$11, %rax
	cmoveq	%rdx, %r12
	cmpq	$12, %rax
	cmoveq	%rdx, %r13
	cmpq	$13, %rax
	cmoveq	%rdx, %r14
	cmpq	$14, %rax
	cmoveq	%rdx, %r15
	cmpq	$23, %rax
	cmoveq	%rdx, %rbp
	jmp	next
ask:	xorl	%ebx, %ebx
	movq	%r12, %rdx
	orq	%r13, %rdx
	orq	%r14, %rdx
	orq	%r15, %rdx
	orq	%rbp, %rdx
	jns	here
	orl	$32, %ebx
here:	movl	$102, %eax
	syscall
	movq	%rax, %r8
	cmpq	%rax, %r12
	je	2f
	orl	$1, %ebx
2:	movl	$107, %eax
	syscall
	movq	%rax, %r9
	cmpq	%rax, %r13
	je	3f
	orl	$2, %ebx
3:	movl	$104, %eax
	syscall
	movq	%rax, %r10
	cmpq	%rax, %r14
	je	4f
	orl	$4, %ebx
4:	movl	$108, %eax
	syscall
	cmpq	%rax, %r15
	je	5f
	orl	$8, %ebx
5:	xorq	%r10, %rax
	xorq	%r8, %r9
	orq	%r9, %rax
	xorl	%edx, %edx
	testq	%rax, %rax
	setne	%dl
	cmpq	%rdx, %rbp
	je	6f
	orl	$16, %ebx
6:	movl	%ebx, %edi
	movl	$60, %eax
	syscall
