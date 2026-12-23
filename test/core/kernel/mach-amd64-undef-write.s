# amd64 on the flat dialect (undef-any-1223, doc/core/SPEC.md §46.8): write with rdx, its third argument, of no defined value (r11's after a
# system call): write reads three (run.ae's `arity`), so it is refused by name, as before. Its descriptor is -1, so that the processor writes nothing.
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$39, %eax
	syscall
	movq	%r11, %rdx
	movq	$-1, %rdi
	leaq	msg(%rip), %rsi
	movl	$1, %eax
	syscall
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
	.size	_start, .-_start
	.data
msg:	.ascii	"x"
