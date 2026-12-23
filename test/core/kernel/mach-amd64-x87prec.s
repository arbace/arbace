# amd64 on the flat dialect (doc/core/SPEC.md §46.4): a sum with x87's precision control at 53 bits, which the processor rounds there. The lowering has
# 64 bits alone, and traps.
# exit: 0
	.text
	.globl	_start
_start:
	pushq	$0x27f
	fldcw	(%rsp)
	fldpi
	fld1
	faddp
	fstpt	-16(%rsp)
	xorl	%edi, %edi
	movl	$60, %eax
	syscall
