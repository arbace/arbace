# amd64 on the flat dialect (undef-any-1223, doc/core/SPEC.md §46.7): mach-amd64-undef-init's call made to the wrong one, two (which stores r11)
# through the call with r11 undefined since the system call: it traps by its name, never a run that reads 0 for r11.
# exit: 2
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$39, %eax
	syscall
	movq	inits+16(%rip), %rax
	movl	$2, %edi
	call	*%rax
	movq	word(%rip), %rdi
	movl	$60, %eax
	syscall
	.size	_start, .-_start
	.type	init0,@function
init0:	movq	$3, word(%rip)
	ret
	.size	init0, .-init0
	.type	two,@function
two:	movq	%r11, kept(%rip)
	movq	%rdi, %rax
	movq	%rax, word(%rip)
	ret
	.size	two, .-two
	.data
	.p2align 3
inits:	.quad	init0, 0, two
word:	.quad	0
kept:	.quad	0
