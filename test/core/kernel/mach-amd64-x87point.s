# amd64 on the flat dialect (doc/core/SPEC.md §46.4): functions reached through a pointer, x87's stack empty at each call as System V's convention has it:
# one that returns a long double, one that returns nothing, one that goes on to the first by a jump through a register, all also where the stack's top was
# lost sight of before (a loop that pushes as often as a number says); a switch's jump with a number on the stack is none of them and goes on,
# and neither is a jump to a place of its own function that memory holds.
# The exit status 0, or the failing step's
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	movl	five(%rip), %ecx
1:	fld1
	decl	%ecx
	jne	1b
	movl	five(%rip), %ecx
2:	fstp	%st(0)
	decl	%ecx
	jne	2b
	movl	$1, %ebx		# 1: the long double, twice its argument
	fldl	three(%rip)
	fstpt	(%rsp)
	movq	calls(%rip), %rax
	call	*%rax
	fistpl	n(%rip)
	cmpl	$6, n(%rip)
	jne	out
	movl	$2, %ebx		# 2: nothing comes back on the stack
	movq	calls+8(%rip), %rax
	call	*%rax
	fnstsw	%ax
	andl	$0x3800, %eax
	jne	out
	movl	$3, %ebx		# 3: a jump to the first one
	movq	calls+16(%rip), %rax
	call	*%rax
	fistpl	n(%rip)
	cmpl	$6, n(%rip)
	jne	out
	movl	$4, %ebx		# 4: a switch with 1 on the stack
	movl	two_(%rip), %edi
	call	choose
	fistpl	n(%rip)
	cmpl	$8, n(%rip)
	jne	out
	movl	$5, %ebx		# 5: a place of the function's own, held in memory, with 1 on the stack
	call	inside
	fistpl	n(%rip)
	cmpl	$2, n(%rip)
	jne	out
	movl	$6, %ebx		# 6: two come back, exchanged before either is taken
	movq	calls+24(%rip), %rax
	call	*%rax
	fxch
	fistpl	n(%rip)
	cmpl	$3, n(%rip)
	jne	out
	fistpl	n(%rip)
	cmpl	$7, n(%rip)
	jne	out
	xorl	%ebx, %ebx
out:	movl	%ebx, %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
	.globl	twice
	.type	twice,@function
twice:	fldt	8(%rsp)
	fadd	%st(0), %st
	ret
	.size	twice, .-twice
	.globl	none
	.type	none,@function
none:	addl	$1, n(%rip)
	ret
	.size	none, .-none
	.globl	on
	.type	on,@function
on:	movq	calls(%rip), %rax
	jmp	*%rax
	.size	on, .-on
	.globl	choose
	.type	choose,@function
choose:	fld1
	cmpl	$3, %edi
	ja	.Lend
	movl	%edi, %edi
	leaq	.Ltab(%rip), %rdx
	movslq	(%rdx,%rdi,4), %rax
	addq	%rdx, %rax
	jmp	*%rax
.Lc0:	fadds	one(%rip)
	ret
.Lc1:	fsubs	one(%rip)
	ret
.Lc2:	fadds	seven(%rip)
	ret
.Lend:	ret
	.size	choose, .-choose
	.globl	pair
	.type	pair,@function
pair:	fldl	three(%rip)
	flds	seven(%rip)
	ret
	.size	pair, .-pair
	.globl	inside
	.type	inside,@function
inside:	leaq	.Lin(%rip), %rax
	movq	%rax, held(%rip)
	fld1
	movq	held(%rip), %rax
	jmp	*%rax
	ret
.Lin:	fadds	one(%rip)
	ret
	.size	inside, .-inside
	.section	.rodata
	.p2align 2
.Ltab:	.long	.Lc0-.Ltab, .Lc1-.Ltab, .Lc2-.Ltab, .Lc0-.Ltab
	.data
	.p2align 3
calls:	.quad	twice, none, on, pair
three:	.quad	0x4008000000000000
five:	.long	5
two_:	.long	2
one:	.long	0x3f800000
seven:	.long	0x40e00000
n:	.long	0
	.p2align 3
held:	.quad	0
