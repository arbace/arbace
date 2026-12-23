# amd64 on the flat dialect (undef-any-1223, a51b's F2; doc/core/SPEC.md §46.8): r11 has no defined value since the system call, and the caller
# keeps it so under bsf's condition (rbx 0); a call through a register goes to h2, which never reads r11, beside g, which stores it: bits kept
# under a condition are the caller's own too, so g is the target that traps by name, and the call to h2 goes on.
# exit: 5
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$39, %eax
	syscall
	movl	za(%rip), %ebx
	bsfq	%rbx, %r11
	movq	inits+8(%rip), %rax
	call	*%rax
	movq	word(%rip), %rdi
	movl	$60, %eax
	syscall
	hlt
	.size	_start, .-_start
	.type	g,@function
g:	movq	%r11, kept(%rip)
	ret
	.size	g, .-g
	.type	h2,@function
h2:	movq	$5, word(%rip)
	ret
	.size	h2, .-h2
	.data
	.p2align 3
inits:	.quad	g, h2
word:	.quad	0
kept:	.quad	0
za:	.long	0
