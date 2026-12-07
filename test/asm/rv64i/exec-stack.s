# rv64i's program (RV9+, RVS108 (a): the executable stack of gcc's nested functions): an object whose .note.GNU-stack is "x"
# (SHF_EXECINSTR, as gcc writes it for a nested function's trampoline) makes the linker's PT_GNU_STACK RWX (GNU ld's rule for
# riscv64), and rv64i then maps the stack executable. The program writes `li a0, 0; ret` onto the stack, flushes the instruction
# cache (fence.i and riscv_flush_icache, 259, as compiler-rt's __clear_cache does) and calls it: exit 0. With the stack RW (lld's
# rule, RVS99 (a)) the call faults (139).
# exit: 0
# stdout: ""
	.text
	.globl	_start
_start:
	addi	sp, sp, -16
	li	t0, 0x00000513		# addi a0, zero, 0
	sw	t0, 0(sp)
	li	t0, 0x00008067		# jalr zero, 0(ra)
	sw	t0, 4(sp)
	mv	a0, sp
	addi	a1, sp, 8
	li	a2, 0
	li	a7, 259			# riscv_flush_icache
	ecall
	fence.i
	li	a0, 7
	jalr	ra, 0(sp)
	li	a7, 93
	ecall

	.section .note.GNU-stack,"x",@progbits
