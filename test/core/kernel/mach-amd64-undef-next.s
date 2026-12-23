# amd64 on the flat dialect (doc/core/SPEC.md §46.7): what follows a call is another function, which stores r11: the callee has left it with no defined value, by
# its system call. Refused; what follows a system call or any other instruction, and is another function's, is asked in the same way.
# Since CRS23 mach-real-arm64, a call that is its function's last instruction is one that does not come back (flat.ae's ends-in-call?): this one
# comes back, and flat stops by name where the processor runs on into keep; the control :falls-after-call is the refusal of before.
# exit: 0
	.text
	.globl	_start
_start:
	call	f
	.type	keep, @function
keep:	movl	%r11d, -8(%rsp)
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
	.size	keep, .-keep
	.type	f, @function
f:	movl	$39, %eax
	syscall
	ret
	.size	f, .-f
