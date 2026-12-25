# asm-statics-1225 (doc/core/SPEC.md §46.10): the program's own mmap, MAP_FIXED, at 0x8000000, where the evaluator keeps its state and
# the segments' bytes: it traps by name, as one over the program's code does, never replacing them (Linux would map it: an address the
# program does not use)
	.text
	.globl	_start
_start:
	li	a0, 0x8000000
	li	a1, 4096
	li	a2, 3
	li	a3, 0x32
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	li	t0, 7
	sd	t0, 0(a0)
	li	a0, 0
	li	a7, 93
	ecall
