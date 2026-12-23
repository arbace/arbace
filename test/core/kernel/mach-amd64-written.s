# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64): what readv and clock_gettime write over bytes with no value
# is written. x87's environment stored on the stack leaves bytes with no value at 16(%rsp), as mach-amd64-envdead's; then readv reads a
# file's eight bytes into two buffers there (5 and 3), and clock_gettime(CLOCK_REALTIME) writes its seconds there, each read back. The
# status names the step that failed.
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$64, %rsp
	movl	$1, %r14d		# 1: the file made
	movl	$2, %eax
	leaq	name(%rip), %rdi
	movl	$0x241, %esi		# O_WRONLY|O_CREAT|O_TRUNC
	movl	$0644, %edx
	syscall
	testq	%rax, %rax
	js	bad
	movq	%rax, %rbx
	movl	$1, %eax
	movq	%rbx, %rdi
	leaq	text(%rip), %rsi
	movl	$8, %edx
	syscall
	cmpq	$8, %rax
	jne	bad
	movl	$3, %eax
	movq	%rbx, %rdi
	syscall
	movl	$2, %r14d		# 2: readv over the environment's bytes
	movl	$2, %eax
	leaq	name(%rip), %rdi
	xorl	%esi, %esi
	syscall
	testq	%rax, %rax
	js	bad
	movq	%rax, %rbx
	fnstenv	(%rsp)
	leaq	16(%rsp), %rax
	movq	%rax, iov(%rip)
	leaq	21(%rsp), %rax
	movq	%rax, iov+16(%rip)
	movl	$19, %eax
	movq	%rbx, %rdi
	leaq	iov(%rip), %rsi
	movl	$2, %edx
	syscall
	cmpq	$8, %rax
	jne	bad
	movq	16(%rsp), %rax
	cmpq	text(%rip), %rax
	jne	bad
	movl	$3, %eax
	movq	%rbx, %rdi
	syscall
	movl	$87, %eax
	leaq	name(%rip), %rdi
	syscall
	movl	$3, %r14d		# 3: clock_gettime over the environment's bytes
	fnstenv	(%rsp)
	movl	$228, %eax
	xorl	%edi, %edi
	leaq	16(%rsp), %rsi
	syscall
	testq	%rax, %rax
	jne	bad
	cmpq	$1700000000, 16(%rsp)
	jl	bad
	xorl	%r14d, %r14d
bad:	movl	%r14d, %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start

	.data
name:	.asciz	"mach-amd64-written.tmp"
text:	.ascii	"abcdefgh"
	.p2align 3
iov:	.quad	0, 5, 0, 3
