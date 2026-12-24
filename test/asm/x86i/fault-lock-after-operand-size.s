# x86i's hand-written program (dropped-words-2-1224, abf570's reading): a lock prefix after the operand-size prefix (66) before an
# instruction that takes none, `66 f0 89 fb`, is #UD on the CPU (Intel SDM vol. 2A, LOCK): SIGILL. LLVM's decoder keeps that f0
# on the mov, which x86i had run.
# exit: 132
	.globl	_start
	.text
_start:
	xorl	%edi, %edi
	.byte	0x66, 0xf0, 0x89, 0xfb
	movl	$60, %eax
	syscall
