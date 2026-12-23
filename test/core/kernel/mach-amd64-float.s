# x87 on the flat dialect (doc/core/SPEC.md §46.4): each operation, called through a register, over pairs of operands and in the four rounding modes. For
# each mode, operation and first operand 8 bytes are written to stdout, mixed from every second operand's result and status word; mach-amd64-float.txt
# is the processor's.
	.text
	.globl	_start
_start:
	leaq	out(%rip), %rbx
	leaq	modes(%rip), %r12
1:	leaq	values(%rip), %r13
	leaq	ops(%rip), %r14
2:	xorl	%ebp, %ebp
	leaq	values(%rip), %r15
3:	fninit
	fldcw	(%r12)
	movq	(%r14), %rax
	call	*%rax
	# a long double comes back on the stack of registers
	fstpt	-24(%rsp)
	fnstsw	%ax
	call	mix
	addq	$16, %r15
	leaq	end(%rip), %rax
	cmpq	%rax, %r15
	jne	3b
	movq	%rbp, (%rbx)
	addq	$8, %rbx
	addq	$16, %r13
	leaq	end(%rip), %rax
	cmpq	%rax, %r13
	jne	2b
	leaq	values(%rip), %r13
	addq	$8, %r14
	leaq	opsend(%rip), %rax
	cmpq	%rax, %r14
	jne	2b
	addq	$2, %r12
	leaq	modesend(%rip), %rax
	cmpq	%rax, %r12
	jne	1b
	# functions that return nothing on it, and one that returns two registers
	fninit
	leaq	values(%rip), %r13
4:	xorl	%ebp, %ebp
	leaq	values(%rip), %r15
5:	leaq	order(%rip), %rax
	call	*%rax
	call	mix16
	addq	$16, %r15
	leaq	end(%rip), %rax
	cmpq	%rax, %r15
	jne	5b
	fnclex
	leaq	parts(%rip), %rax
	call	*%rax
	fstpt	-24(%rsp)
	movq	-24(%rsp), %rax
	addq	%rax, %rbp
	fstpt	-24(%rsp)
	fnstsw	%ax
	call	mix
	movq	%rbp, (%rbx)
	addq	$8, %rbx
	addq	$16, %r13
	leaq	end(%rip), %rax
	cmpq	%rax, %r13
	jne	4b
	# registers whose number is known only as it runs
	movl	$7, %ecx
6:	xorl	%ebp, %ebp
	call	heap
	fstpt	-24(%rsp)
	fnstsw	%ax
	call	mix
	movq	%rbp, (%rbx)
	addq	$8, %rbx
	decl	%ecx
	jns	6b
	# all of the state, stored and loaded again
	xorl	%ebp, %ebp
	call	whole
	fstpt	-24(%rsp)
	fnstsw	%ax
	call	mix
	movq	%rbp, (%rbx)
	addq	$8, %rbx
	leaq	out(%rip), %rsi
	movq	%rbx, %rdx
	subq	%rsi, %rdx
	movl	$1, %edi
	movl	$1, %eax
	syscall
	movl	$60, %eax
	xorl	%edi, %edi
	syscall

# RBP with the 80 bits at -24(%rsp) of the caller and the status word AX, but for C0, C2 and C3 and what waits
mix:	andl	$0x3a7f, %eax
	movzwl	-8(%rsp), %edx
	shll	$16, %edx
	xorl	%edx, %eax
	xorq	-16(%rsp), %rax
mix16:	movabsq	$0x9e3779b97f4a7c15, %rdx
	xorq	%rax, %rbp
	imulq	%rdx, %rbp
	movq	%rbp, %rdx
	shrq	$29, %rdx
	xorq	%rdx, %rbp
	ret

	.macro	two name
\name:	fldt	(%r13)
	fldt	(%r15)
	.endm
	.macro	one name
\name:	fldt	(%r13)
	.endm
	two	plus
	faddp
	ret
	two	minus
	fsubp
	ret
	two	turned
	fsubrp
	ret
	two	times
	fmulp
	ret
	two	over
	fdivp
	ret
	two	under
	fdivrp
	ret
	two	power
	fscale
	fstp	%st(1)
	ret
	two	rest
	fprem
	fstp	%st(1)
	ret
	two	near
	fprem1
	fstp	%st(1)
	ret
	two	choice
	fcomi	%st(1), %st
	fcmovb	%st(1), %st
	fstp	%st(1)
	ret
	two	change
	fxch	%st(1)
	fsubp	%st, %st(1)
	ret
	one	root
	fsqrt
	ret
	one	round
	frndint
	ret
	one	turn
	fchs
	fldpi
	faddp
	ret
	one	single
	fstps	-8(%rsp)
	flds	-8(%rsp)
	ret
	one	double
	fstpl	-8(%rsp)
	fldl	-8(%rsp)
	ret
	one	int16
	fistps	-8(%rsp)
	filds	-8(%rsp)
	ret
	one	int32
	fistpl	-8(%rsp)
	fildl	-8(%rsp)
	ret
	one	int64
	fistpll	-8(%rsp)
	fildll	-8(%rsp)
	ret
	one	cut64
	fisttpll	-8(%rsp)
	fildll	-8(%rsp)
	ret
	one	memory
	fadds	single1(%rip)
	fmull	double1(%rip)
	fidivl	int1(%rip)
	fisubrs	int1(%rip)
	ret
	one	loads
	fld1
	fldl2e
	fldz
	fldln2
	faddp
	faddp
	fmulp
	fmulp
	ret
# what the quotient's bits are, C0 to C3 as a number
bits:	fldt	(%r15)
	fldt	(%r13)
	fprem
	fnstsw	%ax
	fstp	%st(1)
	fstp	%st(0)
	movw	%ax, -8(%rsp)
	filds	-8(%rsp)
	ret

# the flags and the codes of the comparisons, in RAX
order:	fldt	(%r13)
	fldt	(%r15)
	fucomi	%st(1), %st
	setb	%cl
	sete	%dl
	setp	%dh
	fcom	%st(1)
	fnstsw	%ax
	andl	$0x477f, %eax
	shll	$16, %eax
	movb	%cl, %al
	shlb	$1, %al
	orb	%dl, %al
	shlb	$1, %al
	orb	%dh, %al
	movl	%eax, %esi
	fxam
	fnstsw	%ax
	andl	$0x4700, %eax
	orl	%esi, %eax
	fcompp
	ret
parts:	fldt	(%r13)
	fxtract
	ret

# RCX numbers more than the first, each above the others, then all of them together
heap:	fld1
	movl	%ecx, %eax
	jmp	2f
1:	fld	%st(0)
	fadds	single1(%rip)
	decl	%eax
2:	testl	%eax, %eax
	jne	1b
	movl	%ecx, %eax
	jmp	4f
3:	fmulp	%st, %st(1)
	decl	%eax
4:	testl	%eax, %eax
	jne	3b
	ret

whole:	fninit
	fldpi
	fld1
	fldl2t
	fnsave	area(%rip)
	fldz
	fstp	%st(0)
	frstor	area(%rip)
	fnstenv	area(%rip)
	fldenv	area(%rip)
	fdivrp
	fsubp
	ret

	.section .rodata
	.p2align 4
single1:	.long	0x40490fdb
int1:	.long	-1234567
double1:	.quad	0x3fd5555555555555
modes:	.short	0x37f, 0x77f, 0xb7f, 0xf7f
modesend:
	.p2align 3
ops:	.quad	plus, minus, turned, times, over, under, power, rest, near, choice, change, root, round, turn, single, double, int16, int32, int64, cut64, memory, loads, bits
opsend:
	.macro	x exponent, significand
	.quad	\significand, \exponent
	.endm
	.p2align 4
values:	x	0, 0
	x	0x8000, 0
	x	0x3fff, 0x8000000000000000
	x	0xbfff, 0xc000000000000000
	x	0x3ffd, 0xaaaaaaaaaaaaaaab
	x	0x3fff, 0x8000000000000001
	x	0x4000, 0xa000000000000000
	x	0xc000, 0xe000000000000000
	x	0x3ffe, 0x8000000000000000
	x	0x401d, 0xfffffffe80000000
	x	0x401e, 0x8000000000000000
	x	0xc03e, 0x8000000000000000
	x	0x403d, 0xffffffffffffffff
	x	0xc03e, 0xdeadbeefcafef00d
	x	0x4062, 0xb504f333f9de6485
	x	0x3f80, 0xffffff8000000001
	x	0x3f6a, 0xc000000000000000
	x	0x407e, 0xffffffffffffffff
	x	0x43fe, 0xfffffffffffffbff
	x	0x43fe, 0xfffffffffffffc00
	x	0xbbcd, 0xc000000000000001
	x	0x3c01, 0x8000000000000400
	x	0x7ffe, 0xffffffffffffffff
	x	0x0001, 0x8000000000000000
	x	0x8000, 0x7fffffffffffffff
	x	0x0000, 0x0000000000000001
	x	0x0000, 0x8000000000000001
	x	0x400c, 0x9c40000000000000
	x	0xc00c, 0xfffe000000000000
	x	0x7fff, 0x8000000000000000
	x	0xffff, 0x8000000000000000
	x	0x7fff, 0xc000000000001234
	x	0xffff, 0xa000000000000000
	x	0x4001, 0x4000000000000000
end:
	.bss
	.p2align 4
area:	.zero	128
out:	.zero	65536
