# asm-statics-2-1225 (doc/core/SPEC.md §46.10): mprotect(PROT_READ | PROT_WRITE) of a page at 0x8000000, where the evaluator keeps its state
# and nothing of the program's is mapped. Linux answers ENOMEM (this program then ends with 0, as on rv64i); crt finds its own page there
# and answered 0. It traps by name.
# exit: 0
	.text
	.globl	_start
_start:
	li	a0, 0x8000000
	li	a1, 4096
	li	a2, 3
	li	a7, 226
	ecall
	addi	a0, a0, 12
	snez	a0, a0
	li	a7, 93
	ecall
