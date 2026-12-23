# amd64 on the flat dialect (doc/core/SPEC.md §46.8): bsr of 0 leaves its register as it was, here r11 with no defined value since the system call, and exit
# asks for it: the processor passes the flags on, the core ends by a trap that names the instruction and the register. In `top`, as in libgcc's __divti3, the
# register is as the caller left it, so it is the caller's system call that puts the trap there.
# exit: 0
	.text
	.globl	_start
_start:
	movl	$39, %eax
	syscall
	xorl	%edi, %edi
	call	top
	movl	%eax, %edi
	movl	$60, %eax
	syscall
	.type	top, @function
top:	bsrq	%rdi, %r11
	movl	%r11d, %eax
	ret
	.size	top, .-top
