# amd64 on the flat dialect (doc/core/SPEC.md §46.4): a function called through a register that leaves two registers on x87's stack, where what follows
# takes one, so no convention's return. The processor goes on; the lowering has counted on one, and traps.
# exit: 0
	.text
	.globl	_start
_start:
	leaq	left(%rip), %rax
	movq	(%rax), %rax
	call	*%rax
	fstpt	-16(%rsp)
	call	none
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
	ud2
	.globl	two
	.type	two, @function
two:	fldpi
	fld1
	ret
	.globl	one
	.type	one, @function
one:	fld1
	ret
	.globl	none
	.type	none, @function
none:	ret
	.data
	.p2align 3
left:	.quad	two, one
