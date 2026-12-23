# amd64 on the flat dialect (doc/core/SPEC.md §46.6): a flag read that has no defined value, OF after a shift by 3. The processor gives it one, and the
# lowering refuses the program by the instruction and the flag.
# exit: 0
	.text
	.globl	_start
_start:
	movl	$3, %eax
	shll	$3, %eax
	jo	1f
1:	xorl	%edi, %edi
	movl	$60, %eax
	syscall
