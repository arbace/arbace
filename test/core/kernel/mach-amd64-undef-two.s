# amd64 on the flat dialect (doc/core/SPEC.md §46.8): r11's bits have no value from two sources, its upper ones since the system call and its low 8 since a bsr
# of 0, when another bsr of 0 keeps both; what is asked for is one of the upper. Both sources' bits must be there still: the trap.
# exit: 2
	.text
	.globl	_start
_start:
	movl	$39, %eax
	syscall
	xorl	%esi, %esi
	movq	%r11, %rbx
	bsrq	%rsi, %rbx
	movzbl	%bl, %ebx
	shlq	$8, %r11
	orq	%rbx, %r11
	bsrq	%rsi, %r11
	shrq	$8, %r11
	movzbl	%r11b, %edi
	movl	$60, %eax
	syscall
