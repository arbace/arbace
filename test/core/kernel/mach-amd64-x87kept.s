# amd64 on the flat dialect (doc/core/SPEC.md §46.4): a call through a register with a number left on x87's stack, which no compiler writes: System V's
# convention has st0 to st7 empty at a call. The processor goes on, adds it to the number that comes back and exits with 0; here it is a trap by name
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	fld1
	movq	calls(%rip), %rax
	call	*%rax
	faddp
	fistpl	n(%rip)
	movl	n(%rip), %edi
	subl	$8, %edi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
	.globl	seven
	.type	seven,@function
seven:	fildl	seven_(%rip)
	ret
	.size	seven, .-seven
	.data
	.p2align 3
calls:	.quad	seven
seven_:	.long	7
n:	.long	0
