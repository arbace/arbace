# mach-real-riscv64 (doc/core/SPEC.md §44.12): ioctl TIOCGWINSZ, by which musl's stdout asks whether it is a terminal: under the judges it is none,
# and the answer is ENOTTY.
# exit: 25
	.text
	.globl	_start
_start:	li	a0, 1
	li	a1, 0x5413
	addi	a2, sp, -64
	li	a7, 29
	ecall
	neg	a0, a0
	li	a7, 93
	ecall
