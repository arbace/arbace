# amd64 on the flat dialect (doc/core/SPEC.md §46.4): x87's control word read. The meaning table has it, the lowering has none of x87's state yet: refused.
# exit: 0
	.text
	.globl	_start
_start:
	subq	$16, %rsp
	fnstcw	(%rsp)
	movzwl	(%rsp), %edi
	subl	$0x37f, %edi
	movl	$60, %eax
	syscall
