# mach-signals-1223 (doc/core/SPEC.md §44.10): SIGUSR2, whose action is the default, is blocked by SIGUSR1's sa_mask, both pending and unblocked
# together: on Linux SIGUSR1's handler runs, and writes its line, before SIGUSR2 ends the program
# exit: 140
# stdout: "handler\n"
	.text
	.globl	_start
_start:
	movq	$1, %r14
	movq	$39, %rax
	syscall
	movq	%rax, mypid(%rip)
	movq	$2, %r14
	movq	$10, %rdi
	leaq	first(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$13, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$3, %r14
	movq	$0, %rdi
	leaq	set(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$4, %r14
	movq	mypid(%rip), %rdi
	movq	$10, %rsi
	movq	$62, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$5, %r14
	movq	mypid(%rip), %rdi
	movq	$12, %rsi
	movq	$62, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$6, %r14
	movq	$1, %rdi
	leaq	set(%rip), %rsi
	movq	$0, %rdx
	movq	$8, %r10
	movq	$14, %rax
	syscall
	cmpq	$0, %rax
	jne	fail
	movq	$21, %r14
	movq	$0, %rdi
	movq	$60, %rax
	syscall
fail:	movq	%r14, %rdi
	movq	$60, %rax
	syscall

handler:	movq	$1, %rdi
	leaq	line(%rip), %rsi
	movq	$8, %rdx
	movq	$1, %rax
	syscall
	ret

restorer:	movq	$15, %rax
	syscall

	.data
	.p2align 3
first:	.quad	handler, 0x4000004, restorer, 0x800
set:	.quad	0xa00
line:	.ascii	"handler\n"
mypid:	.quad	0
