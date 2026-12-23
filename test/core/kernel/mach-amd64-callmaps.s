# amd64 on the flat dialect (doc/core/SPEC.md §46.9): pages that a system call makes have a value, where bytes with none stood (fnstenv leaves sixteen, from 12 on): a page
# that mmap makes anew where one was; the place mremap moves a page to, and what it grows by. The status names the step.
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:
	movl	$1, %r14d
	xorl	%edi, %edi
	movl	$4096, %esi
	movl	$0x22, %r10d
	call	map
	movq	%rax, %r12
	fnstenv	(%r12)
	movq	%r12, %rdi
	movl	$4096, %esi
	movl	$11, %eax
	syscall
	movq	%r12, %rdi
	movl	$100, %esi
	movl	$0x32, %r10d
	call	map
	cmpq	%r12, %rax
	jne	bad
	movq	12(%r12), %rax
	orq	20(%r12), %rax
	jne	bad
	# three pages with such bytes go, and the page grows to three: their place is asked for so that crt, which gives its places in turn, moves it there
	movl	$2, %r14d
	leaq	8192(%r12), %rdi
	movl	$12288, %esi
	movl	$0x22, %r10d
	call	map
	movq	%rax, %r13
	fnstenv	(%r13)
	fnstenv	4096(%r13)
	fnstenv	8192(%r13)
	movq	%r13, %rdi
	movl	$12288, %esi
	movl	$11, %eax
	syscall
	movq	$77, 12(%r12)
	movq	%r12, %rdi
	movl	$4096, %esi
	movl	$12288, %edx
	movl	$1, %r10d
	movl	$25, %eax
	syscall
	cmpq	$-4096, %rax
	ja	bad
	cmpq	$77, 12(%rax)
	jne	bad
	movq	20(%rax), %rcx
	orq	4108(%rax), %rcx
	orq	8204(%rax), %rcx
	jne	bad
	xorl	%r14d, %r14d
bad:	movl	%r14d, %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start

	.type	map,@function
map:	movl	$3, %edx
	movq	$-1, %r8
	xorl	%r9d, %r9d
	movl	$9, %eax
	syscall
	ret
	.size	map, .-map
