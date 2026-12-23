# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, where undef-any's arity meets `written`'s hold): clock_gettime,
# whose timespec is the program's own code, with RDX, its third register, holding r11's bits that have no value since the system call
# before. clock_gettime reads two arguments (`arity`): RDX is not asked about, and the hold traps by name (Linux: EFAULT, 14); were
# every register read, the lowering would refuse it for RDX (the control :arity-none).
# exit: 14
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$39, %eax
	syscall
	movq	%r11, %rdx
	movl	$228, %eax
	xorl	%edi, %edi
	leaq	_start(%rip), %rsi
	syscall
	movq	%rax, %rdi
	negq	%rdi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
