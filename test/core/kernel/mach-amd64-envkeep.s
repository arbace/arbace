# amd64 on the flat dialect (doc/core/SPEC.md §46.8): x87's environment and its whole state as fnstenv and fnsave store them: the words that the table has, a store over the
# bytes that it gives no value, which then have one, part by part, and fldenv of an environment changed. The status names what is wrong.
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$256, %rsp
	pushq	$0xf7f
	fldcw	(%rsp)
	popq	%rax
	fld1
	fldz
	fld1
	fchs
	fdiv	%st(2), %st
	fnstenv	(%rsp)
	movl	$1, %edi
	cmpl	$0xffff0f7f, (%rsp)
	jne	bad
	movl	$2, %edi
	movl	4(%rsp), %eax
	andl	$0xffffb8ff, %eax
	cmpl	$0xffff2800, %eax
	jne	bad
	movl	$3, %edi
	cmpl	$0xffff13ff, 8(%rsp)
	jne	bad
	# eight bytes of the sixteen written: those alone are read
	movl	$4, %edi
	movq	$-2, 12(%rsp)
	cmpq	$-2, 12(%rsp)
	jne	bad
	movw	$3, 20(%rsp)
	movb	$5, 22(%rsp)
	cmpb	$5, 22(%rsp)
	jne	bad
	cmpw	$3, 20(%rsp)
	jne	bad
	# the mode put back by fldenv, a flag raised in the image
	movl	$5, %edi
	movw	$0x37f, (%rsp)
	orb	$4, 4(%rsp)
	fldenv	(%rsp)
	fnstcw	32(%rsp)
	cmpw	$0x37f, 32(%rsp)
	jne	bad
	fnstsw	%ax
	testb	$4, %al
	je	bad
	# all of it: -1 on top
	movl	$6, %edi
	fnsave	64(%rsp)
	movabsq	$0x8000000000000000, %rax
	cmpq	%rax, 92(%rsp)
	jne	bad
	cmpw	$0xbfff, 100(%rsp)
	jne	bad
	movl	$7, %edi
	fnstsw	%ax
	testw	%ax, %ax
	jne	bad
	frstor	64(%rsp)
	fistpl	32(%rsp)
	cmpl	$-1, 32(%rsp)
	jne	bad
	xorl	%edi, %edi
bad:	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
