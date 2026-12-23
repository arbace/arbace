# amd64 on the flat dialect (doc/core/SPEC.md §46.6): a call through a register is the last instruction before another function, g, which it goes on to. What it
# leaves on x87's stack is not known: `two` leaves 6 and 7, `none` nothing, and g, which is also called where the stack has 1, reads what is on top.
# The processor goes on and exits with 7. Since mach-real a call at its function's end is taken not to come back, and one that does traps by that name.
# exit: 7
	.text
	.globl	_start
	.type	_start,@function
_start:	xorl	%ebx, %ebx
	fld1
	call	g
	fstp	%st(0)
	movl	$1, %ebx
	movq	calls(%rip), %rax
	call	*%rax
	.size	_start, .-_start
	.globl	g
	.type	g,@function
g:	fistl	n(%rip)
	testl	%ebx, %ebx
	jne	1f
	ret
1:	movl	n(%rip), %edi
	movl	$60, %eax
	syscall
	ud2
	.size	g, .-g
	.globl	two
	.type	two,@function
two:	fildl	six(%rip)
	fildl	seven(%rip)
	ret
	.size	two, .-two
	.globl	none
	.type	none,@function
none:	ret
	.size	none, .-none
	.data
	.p2align 3
calls:	.quad	two, none
six:	.long	6
seven:	.long	7
n:	.long	0
