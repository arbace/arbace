# x86i's hand-written program (dropped-words-2-1224): a lock prefix met in raw bytes before an instruction that takes none,
# `f0 89 fb` (lock movl %edi, %ebx, which the assembler refuses as gas does), is #UD (Intel SDM vol. 2A, LOCK): SIGILL, as the
# CPU raises it; it had run as a plain mov, status 0.
# exit: 132
	.globl	_start
	.text
_start:
	xorl	%edi, %edi
	.byte	0xf0
	movl	%edi, %ebx
	movl	$60, %eax
	syscall
