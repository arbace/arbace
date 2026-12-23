# amd64 on the flat dialect (doc/core/SPEC.md §46.8; CRS23 mach-real-amd64): mach-amd64-undef-two.s with its zero by `xorl %esi, %esi`, a number
# the lowering knows (an instruction's own let, since CRS23 mach-real-amd64): bsr of 0 keeps r11 for certain, no condition, and the exit's
# argument made of bits with no value is refused where the program is lowered, not trapped where it runs.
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
