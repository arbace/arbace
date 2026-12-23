# mach-real-riscv64 (doc/core/SPEC.md §44.12): mremap of the page that holds the text, which moves it away: by Linux's rule the program ends with 139 at its
# next instruction (not run: rv64i answers every mremap ENOMEM and ends with 3); the core traps by name before it asks.
# exit: 139
	.text
	.globl	_start
_start:	la	a0, _start
	li	t0, -4096
	and	a0, a0, t0
	li	a1, 4096
	li	a2, 8192
	li	a3, 1
	li	a7, 216
	ecall
	li	a0, 3
	li	a7, 93
	ecall
