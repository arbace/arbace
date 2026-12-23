# amd64 on the flat dialect (undef-any-1223, doc/core/SPEC.md §46.8): exit with rsi of no defined value (r11's after a system call). exit reads
# one argument (run.ae's `arity`), rdi, by its number known in the block: it runs. Before, a system call needed all six.
# exit: 5
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	$39, %eax
	syscall
	movq	%r11, %rsi
	movl	$5, %edi
	movl	$60, %eax
	syscall
	.size	_start, .-_start
