# asm-large-1225 (doc/core/SPEC.md §46.10): a mapping of 1 GiB, then a frame of 9 MiB: Linux's mappings lie 128 MiB or more below the stack's top, some 120 MiB below its limit of 8 MiB, and the store
# faults; crt put the mapping right under the stack (PlaceLarge, the highest room below MapBase) and the store went into it, the run ending 0
# exit: 139
	.text
	.globl	_start
_start:
	li	a0, 0
	li	a1, 0x40000000
	li	a2, 3
	li	a3, 0x22
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	li	t0, 9437184
	sub	sp, sp, t0
	sd	zero, 0(sp)
	li	a0, 0
	li	a7, 93
	ecall
