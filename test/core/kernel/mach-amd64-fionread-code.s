# amd64 on the flat dialect (doc/core/SPEC.md §46.9; crt-silent-1223): ioctl's FIONREAD whose int is the program's own code, which Linux
# answers with EFAULT (the text is not writable) and the judge refuses by name, held off by `written`'s entry (main, 12-23).
# exit: 14
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$2, %eax		# the file made, of eight bytes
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
	movl	$16, %eax
	movq	%rbx, %rdi
	movl	$0x541b, %esi
	leaq	_start(%rip), %rdx
	syscall
	negq	%rax
bad:	movq	%rax, %rdi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start

	.data
name:	.asciz	"mach-amd64-fionread-code.tmp"
text:	.ascii	"abcdefgh"
