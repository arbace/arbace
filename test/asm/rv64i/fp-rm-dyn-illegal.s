# rv64i's program (doc/asm/RISCV64-SURVEY.md, "As built: RV7, floating point"): frm holding 5 (reserved) is legal to write and
# read, and an instruction with a static rm runs under it; an instruction whose rm is DYN is then an illegal instruction: SIGILL
# exit: 132
	.text
	.globl	_start
_start:
	fsrmi	5
	frrm	t0
	li	t1, 5
	bne	t0, t1, fail
	li	t0, 0x3ff0000000000000
	fmv.d.x	ft0, t0
	fadd.d	ft1, ft0, ft0, rne
	fadd.d	ft1, ft0, ft0, dyn
fail:
	li	a0, 1
	li	a7, 93
	ecall
