# amd64 on the flat dialect (doc/core/SPEC.md §46.4): a sine by x87. The manual bounds its error and gives no value: refused by name.
# exit: 0
	.text
	.globl	_start
_start:
	fldpi
	fsin
	fstp	%st(0)
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
