# mach-real-riscv64 (doc/core/SPEC.md §44.12): the calls musl's fopen, fread, fclose and remove make: a file created by openat and written, opened again,
# read by readv into two buffers, unlinked by unlinkat, and gone: openat's ENOENT. The exit's status is the first that is wrong.
# exit: 0
# stdout: "hello"
	.text
	.globl	_start
_start:	li	a0, -100
	la	a1, path
	li	a2, 0x241
	li	a3, 0x1b6
	li	a7, 56
	ecall
	mv	s0, a0
	li	s1, 1
	bltz	a0, out
	la	a1, text
	li	a2, 5
	li	a7, 64
	ecall
	li	s1, 2
	li	t0, 5
	bne	a0, t0, out
	mv	a0, s0
	li	a7, 57
	ecall
	li	a0, -100
	la	a1, path
	li	a2, 0
	li	a7, 56
	ecall
	mv	s0, a0
	li	s1, 3
	bltz	a0, out
	la	a1, iov
	li	a2, 2
	li	a7, 65
	ecall
	li	s1, 4
	li	t0, 5
	bne	a0, t0, out
	li	a0, 1
	la	a1, one
	li	a2, 5
	li	a7, 64
	ecall
	li	a0, -100
	la	a1, path
	li	a2, 0
	li	a7, 35
	ecall
	li	s1, 5
	bnez	a0, out
	li	a0, -100
	la	a1, path
	li	a2, 0
	li	a7, 56
	ecall
	li	s1, 6
	li	t0, -2
	bne	a0, t0, out
	li	s1, 0
out:	mv	a0, s1
	li	a7, 93
	ecall
	.section .rodata
path:	.asciz	"mach-riscv64-files.tmp"
text:	.ascii	"hello"
	.data
	.p2align 3
iov:	.dword	one, 2
	.dword	one+2, 14
one:	.zero	16
