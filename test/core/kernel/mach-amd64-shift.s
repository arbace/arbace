# CRS23 A7: flags read after a shift by a number that the instruction holds: they are set when it is not 0, and OF when it is 1; a shift
# by 0 leaves those before it (doc/core/SPEC.md §46.6)
# exit: 0
	.text
	.globl	_start
_start:	mov	$0x80000000, %eax
	mov	$1, %edi
	shr	$31, %eax
	je	fail
	mov	$2, %edi
	shr	$1, %eax
	jne	fail
	jno	next			# OF of a shift by 1: the bit that was the first
	jmp	fail
next:	mov	$3, %edi
	mov	$0x40000000, %ecx
	shl	$1, %ecx
	jno	fail
	mov	$4, %edi
	cmp	%ecx, %ecx
	.byte	0xc1, 0xe9, 0x00	# shr $0, %ecx
	jne	fail
	mov	$5, %edi
	xor	%edx, %edx
	mov	$-8, %rax
	sar	$3, %rax
	jns	fail
	sar	$63, %rdx
	js	fail
	xor	%edi, %edi
fail:	mov	$60, %eax
	syscall
