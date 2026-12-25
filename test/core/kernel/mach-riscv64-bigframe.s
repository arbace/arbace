# asm-large-1225 (doc/core/SPEC.md §46.10): a frame of 9 MiB, past the stack's 8 MiB (Linux's RLIMIT_STACK): its store faults, as Linux's does
# exit: 139
	.text
	.globl	_start
_start:
	li	t0, 9437184
	sub	sp, sp, t0
	sd	zero, 0(sp)
	li	a0, 0
	li	a7, 93
	ecall
