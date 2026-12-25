# riscv-gcc-1225 (doc/core/SPEC.md §46.10): a .bss of 128 MiB, which ends past 0x8000000, where crt keeps its own static data (the
# state's, the segments' bytes): refused by name, never mapped over it
# exit: 0
	.text
	.globl	_start
_start:
	lui	t0, %hi(arena)
	sd	zero, %lo(arena)(t0)
	li	a0, 0
	li	a7, 93
	ecall
	.bss
arena:	.zero	134217728
