# asm-statics-2-1225 (doc/core/SPEC.md §46.10): clock_gettime into 0x8000000, where the evaluator keeps its state and nothing of the program's
# is mapped. Linux answers EFAULT (this program then ends with 0); crt wrote the time over the state, its registers, and answered 0. It traps by name.
# exit: 0
	.text
	.globl	_start
_start:
	li	a0, 0
	li	a1, 0x8000000
	li	a7, 113
	ecall
	addi	a0, a0, 14
	snez	a0, a0
	li	a7, 93
	ecall
