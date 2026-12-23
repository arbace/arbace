# amd64 on the flat dialect (doc/core/SPEC.md §47.11; CRS23 mach-real-amd64, zlib's minigzip): open with O_CREAT, write, close; open again,
# fcntl(F_GETFL), readv into two buffers, close; unlink, and open once more, which fails with ENOENT. Passed on to crt, as Linux takes
# them. The status: the bytes read back (5 + 3), plus F_GETFL's access mode (O_RDONLY, 0), plus 30 when the last open gave -ENOENT. Linux: 38.
# exit: 38
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$2, %eax
	movq	$name, %rdi
	movl	$0x241, %esi		# O_WRONLY|O_CREAT|O_TRUNC
	movl	$0644, %edx
	syscall
	movq	%rax, %rbx
	movl	$1, %eax
	movq	%rbx, %rdi
	movq	$text, %rsi
	movl	$8, %edx
	syscall
	movl	$3, %eax
	movq	%rbx, %rdi
	syscall
	movl	$2, %eax
	movq	$name, %rdi
	xorl	%esi, %esi
	syscall
	movq	%rax, %rbx
	movl	$72, %eax
	movq	%rbx, %rdi
	movl	$3, %esi		# F_GETFL
	syscall
	andl	$3, %eax
	movq	%rax, %r12
	movl	$19, %eax
	movq	%rbx, %rdi
	movq	$iov, %rsi
	movl	$2, %edx
	syscall
	addq	%rax, %r12
	movl	$3, %eax
	movq	%rbx, %rdi
	syscall
	movl	$87, %eax
	movq	$name, %rdi
	syscall
	movl	$2, %eax
	movq	$name, %rdi
	xorl	%esi, %esi
	syscall
	cmpq	$-2, %rax
	jne	1f
	addq	$30, %r12
1:	movq	%r12, %rdi
	movl	$60, %eax
	syscall
	.data
name:	.asciz	"mach-amd64-files.tmp"
text:	.ascii	"abcdefgh"
	.p2align 3
iov:	.quad	buf1, 5, buf2, 3
	.bss
buf1:	.zero	8
buf2:	.zero	8
