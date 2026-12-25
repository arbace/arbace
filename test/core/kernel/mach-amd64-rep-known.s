# asm-ordinary-1225 (doc/core/SPEC.md §46.6): the registers after a string instruction under rep whose first address and count are numbers known
# where it is lowered, each used as it is left: rep movsb, rep stosq, repne scasb, repe cmpsb, up and down. They had kept the numbers from
# before the loop, as gcc's `movl $buf, %edi; movl $2, %ecx; rep stosq; movl $0, (%rdi)` has them.
# exit: 0
# stdout: "forward!\nbackward\n20 8 3 9\n"
	.text
	.globl	_start
_start:	xorl	%r12d, %r12d
	movl	$src, %esi
	movl	$buf, %edi
	movl	$7, %ecx
	rep movsb
	movw	$0x0a21, (%rdi)		# "!\n" where the copy ended
	addl	$1, %ecx		# and a count of none
	movl	%ecx, %edx
	addl	$8, %edx
	movl	$buf, %esi
	call	write
	movl	$src+19, %esi		# down: "backward" ends where it began
	movl	$buf+31, %edi
	movl	$8, %ecx
	std
	rep movsb
	cld
	movb	$10, 9(%rdi)
	leaq	1(%rdi), %rsi
	movl	$9, %edx
	call	write
	movl	$src, %edi		# strlen: 20
	xorl	%eax, %eax
	movq	$-1, %rcx
	repne scasb
	notq	%rcx
	leaq	-1(%rcx), %rax
	call	digits
	movl	$src, %esi		# 8 of 9 left after the first difference, the first
	movl	$src+8, %edi
	movl	$9, %ecx
	repe cmpsb
	movl	%ecx, %eax
	call	digits
	movl	$buf, %edi		# two eightbytes, then the bytes after them
	movl	$2, %ecx
	xorl	%eax, %eax
	rep stosq
	movb	$3, (%rdi)
	movzbl	buf+16(%rip), %eax
	call	digits
	movl	$buf+16, %edi		# up to a zero that is found: 9 bytes
	movl	$32, %ecx
	movb	$7, buf+24(%rip)
	movb	$7, %al
	repne scasb
	leaq	-16(%rdi), %rax
	subq	$buf, %rax
	call	digits
	movb	$10, -1(%r12)
	movl	$out, %esi
	movq	%r12, %rdx
	subq	%rsi, %rdx
	call	write
	xorl	%edi, %edi
	movl	$231, %eax
	syscall
write:	movl	$1, %edi
	movl	$1, %eax
	syscall
	ret
# %rax below 100 in decimal at %r12 (0 first: out), a blank after it
digits:	testq	%r12, %r12
	jne	1f
	movl	$out, %r12d
1:	xorl	%edx, %edx
	movl	$10, %ecx
	divq	%rcx
	testl	%eax, %eax
	je	2f
	addb	$'0', %al
	movb	%al, (%r12)
	incq	%r12
2:	addb	$'0', %dl
	movb	%dl, (%r12)
	movb	$' ', 1(%r12)
	addq	$2, %r12
	ret
	.section .rodata
src:	.string	"forward and backward"
	.bss
	.balign	16
buf:	.zero	64
out:	.zero	32
