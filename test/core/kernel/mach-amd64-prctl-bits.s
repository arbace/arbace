# amd64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): arch_prctl's code with bits above
# the low 32 (0x100001002, ARCH_SET_FS): Linux takes an int
# exit: 0
	.text
	.globl	_start
	.type	_start,@function
_start:	subq	$256, %rsp
	movl	$158, %eax
	movabsq	$0x100001002, %rdi
	leaq	_start(%rip), %rsi
	syscall
	movq	%rax, %rdi
	movl	$60, %eax
	syscall
	ud2
	.size	_start, .-_start
