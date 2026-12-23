# amd64 on the flat dialect (undef-any-1223, a51b's F1; doc/core/SPEC.md §46.8): r11 has no defined value since the system call; a call through
# a register goes to h, which keeps r11 under bsf's condition (rbx 0: the destination left as it was) and stores it, beside g, which stores r11
# (a target that traps by name). h's kept site still traps: "BSF64rr leaves R11 as it was". The processor exits with r11's low byte (its flags).
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$39, %eax
	syscall
	movl	za(%rip), %ebx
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
	.type	h,@function
h:	bsfq	%rbx, %r11
	movq	%r11, word(%rip)
	ret
	.size	h, .-h
	.data
	.p2align 3
inits:	.quad	g, h
word:	.quad	0
kept:	.quad	0
za:	.long	0
