# amd64 on the flat dialect (doc/core/SPEC.md §46.9; crt-silent-1223): ioctl's FIONREAD writes four bytes, what a read of the file would
# find (five), over bytes with no value, x87's environment's at 16(%rsp) as mach-amd64-envdead's; they are read back. The status
# names the step that failed.
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$64, %rsp
	movl	$1, %r14d		# 1: the file
	movl	$2, %eax		# the file made, of eight bytes
	leaq	name(%rip), %rdi
	movl	$0x242, %esi		# O_RDWR|O_CREAT|O_TRUNC
	movl	$0644, %edx
	syscall
	testq	%rax, %rax
	js	bad
	movq	%rax, %rbx
	movl	$87, %eax
	leaq	name(%rip), %rdi
	syscall
	movl	$1, %eax
	movq	%rbx, %rdi
	leaq	text(%rip), %rsi
	movl	$8, %edx
	syscall
	movl	$8, %eax		# lseek(fd, 3, SEEK_SET): five left
	movq	%rbx, %rdi
	movl	$3, %esi
	xorl	%edx, %edx
	syscall
	movl	$2, %r14d		# 2: FIONREAD over the environment's bytes
	fnstenv	(%rsp)
	movl	$16, %eax
	movq	%rbx, %rdi
	movl	$0x541b, %esi
	leaq	16(%rsp), %rdx
	syscall
	testq	%rax, %rax
	jne	bad
	cmpl	$5, 16(%rsp)
	jne	bad
	xorl	%r14d, %r14d
bad:	movl	%r14d, %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start

	.data
name:	.asciz	"mach-amd64-fionread.tmp"
text:	.ascii	"abcdefgh"
