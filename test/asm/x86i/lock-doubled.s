# x86i's hand-written program (dropped-words-2-1224, abf570's reading): a lock prefix doubled (`f0 f0 01 07`) runs on the CPU, as
# do lockable instructions with 66 or a segment byte before the f0 (`66 f0 01 07`, `2e f0 ff 07`): 2 + 3 + 1 + 1 = 7. Each f0 of a
# run is LLVM's LOCK_PREFIX, the instruction they lock the add; it had been SIGILL.
# exit: 7
	.globl	_start
	.text
_start:
	leaq	-8(%rsp), %rdi
	movl	$2, (%rdi)
	movl	$3, %eax
	.byte	0xf0, 0xf0, 0x01, 0x07
	movl	$1, %eax
	.byte	0x66, 0xf0, 0x01, 0x07
	.byte	0x2e, 0xf0, 0xff, 0x07
	movl	(%rdi), %edi
	movl	$60, %eax
	syscall
