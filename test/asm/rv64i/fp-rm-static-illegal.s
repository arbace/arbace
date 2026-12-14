# rv64i's program (doc/asm/RISCV64-SURVEY.md, "As built: RV7, floating point"): an instruction whose static rm is 5 (reserved;
# fadd.d ft1, ft0, ft0 with rm 101, written as its word since no assembler takes the mode) is an illegal instruction: SIGILL
# exit: 132
	.text
	.globl	_start
_start:
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft0, t0
	fadd.d	ft1, ft0, ft0, rmm
	.word	0x020050d3
	li	a0, 1
	li	a7, 93
	ecall
