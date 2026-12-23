# mach-real-riscv64 (doc/core/SPEC.md §44.12): readv whose second buffer is in the text: the kernel fills the first and answers EFAULT at the second
# only when there is something to read (standard input is empty here: 0); the core traps by name before it asks.
# exit: 0
	.text
	.globl	_start
_start:	li	a0, 0
	la	a1, iov
	li	a2, 2
	li	a7, 65
	ecall
	li	a7, 93
	ecall
	.p2align 2
f:	ret
	.data
	.p2align 3
iov:	.dword	buf, 4
	.dword	f, 4
buf:	.zero	8
