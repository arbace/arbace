# asm-large-1225 (doc/core/SPEC.md §46.10): 10,000 sections of their own (orphans: the linker keeps each by its name), a byte of 1 in each, read through a
# table of their addresses: 10,000
# exit: 0
	.text
	.globl	_start
	.macro sec
	.pushsection .s\@,"aw",@progbits
b\@:	.byte	1
	.popsection
	.pushsection dptrs,"aw",@progbits
	.quad	b\@
	.popsection
	.endm
_start:	leaq	__start_dptrs(%rip), %rbx
	leaq	__stop_dptrs(%rip), %r12
	xorl	%edi, %edi
1:	cmpq	%r12, %rbx
	je	2f
	movq	(%rbx), %rax
	movzbl	(%rax), %eax
	addl	%eax, %edi
	addq	$8, %rbx
	jmp	1b
2:	xorl	%eax, %eax
	cmpl	$10000, %edi
	setne	%al
	movl	%eax, %edi
	movl	$60, %eax
	syscall
	.rept	10000
	sec
	.endr
