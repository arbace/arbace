# amd64 on the flat dialect (doc/core/SPEC.md §47.11; CRS23 mach-real-amd64): arch_prctl of a code the judge has no meaning for
# (ARCH_GET_CPUID, 0x1011): a trap by name, where Linux answers by its own (1 on this processor without CPUID faulting).
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$158, %eax
	movl	$0x1011, %edi
	xorl	%esi, %esi
	syscall
	movl	%eax, %edi
	movl	$60, %eax
	syscall
