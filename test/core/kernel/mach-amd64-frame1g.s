# asm-large-1225 (doc/core/SPEC.md §46.10): a mapping of 1 GiB, then a frame of 9 MiB: Linux's mappings lie 128 MiB or more below the stack's top, some 120 MiB below its limit of 8 MiB, and the store
# faults; crt put the mapping right under the stack (PlaceLarge, the highest room below MapBase) and the store went into it, the run ending 0
# exit: 139
	.text
	.globl	_start
_start:	movl	$9, %eax
	xorl	%edi, %edi
	movl	$0x40000000, %esi
	movl	$3, %edx
	movl	$0x22, %r10d
	movq	$-1, %r8
	xorl	%r9d, %r9d
	syscall
	subq	$0x900000, %rsp
	movq	$0, (%rsp)
	movl	$60, %eax
	xorl	%edi, %edi
	syscall
