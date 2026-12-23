# riscv64 on the flat dialect (doc/core/SPEC.md §46.9; CRS23 mach-real-amd64, a review's finding of 12-23): read(0, _start, -_start), a
# length whose end wraps to 0: held off the code by name (Linux: EFAULT, 14)
# exit: 14
	.text
	.globl	_start
_start:	li	a0, 0
	la	a1, _start
	neg	a2, a1
	li	a7, 63
	ecall
	neg	a0, a0
	li	a7, 93
	ecall
