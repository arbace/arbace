# CRS23 row 36 (doc/core/SPEC.md §44.11), the review's F2 in x86-64's order: clone with CLONE_VM|CLONE_THREAD alone (no CLONE_SIGHAND). Linux:
# -EINVAL (CLONE_THREAD needs CLONE_SIGHAND), "ok" and 0; a thread made instead ends with 8 (the parent) or 9 (the child).
# exit: 0
# stdout: "ok\n"
	.text
	.globl	_start
_start:	movl	$0x10100, %edi
	leaq	stktop(%rip), %rsi
	xorl	%edx, %edx
	xorl	%r10d, %r10d
	xorl	%r8d, %r8d
	movl	$56, %eax
	syscall
	testq	%rax, %rax
	jz	child
	cmpq	$-22, %rax
	jne	made
	movl	$1, %edi
	leaq	okmsg(%rip), %rsi
	movl	$3, %edx
	movl	$1, %eax
	syscall
	xorl	%edi, %edi
	movl	$231, %eax
	syscall
made:	movl	$8, %edi
	movl	$231, %eax
	syscall
child:	movl	$9, %edi
	movl	$231, %eax
	syscall
	.data
okmsg:	.ascii	"ok\n"
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
