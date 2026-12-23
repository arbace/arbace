# amd64 on the flat dialect (doc/core/SPEC.md §46.9): what a system call writes has a value, where bytes with none stood (fnstenv leaves sixteen, from 12 on): readv's, in
# two buffers, as many as it read; clock_gettime's; a page that mmap makes anew where one was; the place mremap moves a page to, and what it grows by. The
# status names the step.
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$128, %rsp
	movl	$1, %r14d
	# a file of 20 bytes
	movl	$-100, %edi
	leaq	name(%rip), %rsi
	movl	$0x242, %edx
	movl	$0600, %r10d
	movl	$257, %eax
	syscall
	testq	%rax, %rax
	js	bad
	movq	%rax, %r12
	movl	%r12d, %edi
	leaq	text(%rip), %rsi
	movl	$20, %edx
	movl	$1, %eax
	syscall
	cmpq	$20, %rax
	jne	bad
	movl	%r12d, %edi
	xorl	%esi, %esi
	xorl	%edx, %edx
	movl	$8, %eax
	syscall
	# 12 to 15, then 16 to 31
	fnstenv	(%rsp)
	leaq	12(%rsp), %rax
	movq	%rax, 64(%rsp)
	movq	$4, 72(%rsp)
	leaq	16(%rsp), %rax
	movq	%rax, 80(%rsp)
	movq	$32, 88(%rsp)
	movl	%r12d, %edi
	leaq	64(%rsp), %rsi
	movl	$2, %edx
	movl	$19, %eax
	syscall
	cmpq	$20, %rax
	jne	bad
	movl	12(%rsp), %eax
	cmpl	$0x33323130, %eax
	jne	bad
	movq	16(%rsp), %rax
	cmpb	$52, %al
	jne	bad
	movl	24(%rsp), %eax
	cmpl	$0x66656463, %eax
	jne	bad
	movl	$-100, %edi
	leaq	name(%rip), %rsi
	xorl	%edx, %edx
	movl	$263, %eax
	syscall
	testq	%rax, %rax
	jne	bad
	movl	$2, %r14d
	fnstenv	(%rsp)
	movl	$1, %edi
	leaq	12(%rsp), %rsi
	movl	$228, %eax
	syscall
	testq	%rax, %rax
	jne	bad
	movq	20(%rsp), %rax
	cmpq	$1000000000, %rax
	jae	bad
	movq	12(%rsp), %rax
	testq	%rax, %rax
	js	bad
	movl	$3, %r14d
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
	movl	$4, %r14d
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

	.section	.rodata
name:	.asciz	"callwrites.txt"
text:	.ascii	"0123456789abcdefghij"
