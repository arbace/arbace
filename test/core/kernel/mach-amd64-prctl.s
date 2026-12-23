# amd64 on the flat dialect (doc/core/SPEC.md §47.11; CRS23 mach-real-amd64, musl's __set_thread_area): arch_prctl(ARCH_SET_FS) sets the
# FS segment's base, a cell, and %fs:0 and %fs:8 read through it; arch_prctl(ARCH_GET_FS) stores it back. The call is the judge's own (run.ae's
# :prctl), never Linux's (the control :prctl-unwritten: the base never set, %fs:0 reads at 0). Linux: 42.
# exit: 42
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$158, %eax
	movl	$0x1002, %edi
	movq	$buf, %rsi
	syscall
	movq	%fs:0, %rbx
	movl	$158, %eax
	movl	$0x1003, %edi
	movq	$slot, %rsi
	syscall
	movq	slot, %rax
	cmpq	$buf, %rax
	jne	1f
	addq	%fs:8, %rbx
	movq	%rbx, %rdi
	movl	$60, %eax
	syscall
1:	movl	$1, %edi
	movl	$60, %eax
	syscall
	.data
	.p2align 3
buf:	.quad	40, 2
slot:	.quad	0
