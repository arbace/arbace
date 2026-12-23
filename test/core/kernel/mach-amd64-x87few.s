# x87 on the flat dialect (doc/core/SPEC.md §46.4), a few results that the program itself holds to what they are; its exit status says which is another.
# mach-amd64-float.s has them all: this one is small, for the controls.
# exit: 0
	.text
	.globl	_start
_start:	subq	$40, %rsp
	# a third to nearest, before any control word is loaded: up
	movl	$1, %ebp
	call	third
	movabsq	$0xaaaaaaaaaaaaaaab, %rax
	cmpq	%rax, (%rsp)
	jne	out
	# and down
	movl	$2, %ebp
	movw	$0x77f, 16(%rsp)
	fldcw	16(%rsp)
	call	third
	movabsq	$0xaaaaaaaaaaaaaaaa, %rax
	cmpq	%rax, (%rsp)
	jne	out
	# inexact, and nothing else
	movl	$3, %ebp
	fnstsw	%ax
	andl	$0x7f, %eax
	cmpl	$0x20, %eax
	jne	out
	# the root of two, up
	movl	$4, %ebp
	movw	$0xb7f, 16(%rsp)
	fldcw	16(%rsp)
	fld1
	fadd	%st(0), %st
	fsqrt
	fstpt	(%rsp)
	movabsq	$0xb504f333f9de6485, %rax
	cmpq	%rax, (%rsp)
	jne	out
	# what is left of 1 by the number below a third: 2 to the -64, its first bit on top
	movl	$5, %ebp
	fldt	below(%rip)
	fld1
	fprem
	fstpt	(%rsp)
	fstp	%st(0)
	movabsq	$0x8000000000000000, %rax
	cmpq	%rax, (%rsp)
	jne	out
	# a number below the least normal one, rounded once
	movl	$6, %ebp
	fildl	low(%rip)
	fldt	third_(%rip)
	fscale
	fstpt	(%rsp)
	fstp	%st(0)
	cmpq	$0x2aab, (%rsp)
	jne	out
	cmpw	$0, 8(%rsp)
	jne	out
	# as many registers as the number in the code's way says: seven ones and what is above each
	movl	$7, %ebp
	movl	five(%rip), %ecx
	fld1
1:	fld	%st(0)
	fadd	%st(0), %st
	decl	%ecx
	jne	1b
	movl	five(%rip), %ecx
2:	faddp
	decl	%ecx
	jne	2b
	fistpl	(%rsp)
	cmpl	$63, (%rsp)
	jne	out
	# a function that returns a long double and one that returns nothing, both through a register; what is on the stack is known again
	fninit
	movl	$8, %ebp
	movq	calls(%rip), %rax
	call	*%rax
	fistpl	(%rsp)
	cmpl	$2, (%rsp)
	jne	out
	movq	calls+8(%rip), %rax
	call	*%rax
	fnstsw	%ax
	andl	$0x3800, %eax
	jne	out
	xorl	%ebp, %ebp
out:	movl	%ebp, %edi
	movl	$60, %eax
	syscall
	ud2

	.globl	third
	.type	third, @function
third:	fld1
	fidivl	three(%rip)
	fstpt	8(%rsp)
	ret
	.globl	two
	.type	two, @function
two:	fld1
	fadd	%st(0), %st
	ret
	.globl	none
	.type	none, @function
none:	ret

	.data
	.p2align 4
third_:	.quad	0xaaaaaaaaaaaaaaab, 0x3ffd
below:	.quad	0xaaaaaaaaaaaaaaaa, 0x3ffd
calls:	.quad	two, none
three:	.long	3
five:	.long	5
low:	.long	-16430
