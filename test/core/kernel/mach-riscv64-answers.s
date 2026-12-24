# crt-silent-1224 (doc/core/SPEC.md §44.13): what crt answers a machine unit's raw calls is Linux's, not a call done otherwise: unlinkat with a flag
# Linux has not is EINVAL (the flag was not read: ENOENT, or the file gone), a write whose count wraps the address space EFAULT (it wrote all that
# is mapped after the buffer), a writev with a length below 0 EINVAL before any byte. The exit's status is the first that is wrong.
# exit: 0
	.text
	.globl	_start
_start:	li	a0, -100
	la	a1, path
	li	a2, 1
	li	a7, 35
	ecall
	li	s1, 1
	li	t0, -22
	bne	a0, t0, out
	li	a0, 1
	la	a1, path
	li	a2, -1
	li	a7, 64
	ecall
	li	s1, 2
	li	t0, -14
	bne	a0, t0, out
	addi	sp, sp, -32
	la	t1, path
	sd	t1, 0(sp)
	li	t2, 1
	sd	t2, 8(sp)
	sd	t1, 16(sp)
	li	t2, -1
	sd	t2, 24(sp)
	li	a0, 1
	mv	a1, sp
	li	a2, 2
	li	a7, 66
	ecall
	li	s1, 3
	li	t0, -22
	bne	a0, t0, out
	li	s1, 0
out:	mv	a0, s1
	li	a7, 93
	ecall
	.section	.rodata
path:	.asciz	"mach-answers.none"
