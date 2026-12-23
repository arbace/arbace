# amd64 on the flat dialect (undef-any-1223, doc/core/SPEC.md §46.7): mach-arm64-undef-init's twin. A system call leaves r11 with no defined
# value, then calls through a register go to functions that read nothing (init0, init1), beside an address-taken function, two, that stores
# r11. The call is settled per target: init0 and init1 go on, two would trap by its name; nothing is refused.
# exit: 7
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$39, %eax
	syscall
	movq	inits(%rip), %rax
	call	*%rax
	movq	inits+8(%rip), %rax
	call	*%rax
	movq	word(%rip), %rdi
	movl	$60, %eax
	syscall
	.size	_start, .-_start
	.type	init0,@function
init0:	movq	$3, word(%rip)
	ret
	.size	init0, .-init0
	.type	init1,@function
init1:	addq	$4, word(%rip)
	ret
	.size	init1, .-init1
	.type	two,@function
two:	movq	%r11, kept(%rip)
	movq	%rdi, %rax
	movq	%rax, word(%rip)
	ret
	.size	two, .-two
	.data
	.p2align 3
inits:	.quad	init0, init1, two
word:	.quad	0
kept:	.quad	0
