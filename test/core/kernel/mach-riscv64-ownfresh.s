# asm-statics-2-1225 (doc/core/SPEC.md §46.10): mmap with MAP_FIXED_NOREPLACE at 0x8000000, where the evaluator keeps its state and nothing of
# the program's is mapped. Linux maps it there (this program then ends with 0, as on rv64i); crt finds its own page and answered EEXIST.
# It traps by name.
# exit: 0
	.text
	.globl	_start
_start:
	li	a0, 0x8000000
	li	a1, 4096
	li	a2, 3
	li	a3, 0x100022
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	li	t0, 0x8000000
	sub	a0, a0, t0
	snez	a0, a0
	li	a7, 93
	ecall
