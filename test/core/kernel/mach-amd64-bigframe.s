# asm-large-1225 (doc/core/SPEC.md §46.10): a frame of 9 MiB, past the stack's 8 MiB (Linux's RLIMIT_STACK): its store faults, as Linux's does
# exit: 139
	.text
	.globl	_start
_start:	subq	$0x900000, %rsp
	movq	$0, (%rsp)
	movl	$60, %eax
	xorl	%edi, %edi
	syscall
