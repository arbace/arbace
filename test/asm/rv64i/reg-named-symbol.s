# rv64i's program (RV9+, the torture's flags and libgcc, doc/asm/RISCV64-SURVEY.md): a function named as a register, `fp`, beside one
# named `s0` (the ABI name of the same register x8), as gcc's torture 930702-1 names its function `fp`. A call, tail, jump or address
# operand reads an identifier as a symbol (RISCVAsmParser's parseCallSymbol, parseBareSymbol, parseJALOffset), so `call fp` calls `fp`,
# not `s0`: llvm-mc 23.1.7 relocates against `fp`. Before the fix the assembler wrote the register's ABI name (`s0`): `call fp`
# returned 1 here (930702-1: `undefined symbol: s0`).
# exit: 0
# stdout: ""
	.text
	.globl	_start
_start:
	call	fp
	bnez	a0, bad
	jal	fp
	bnez	a0, bad
	la	t0, fp
	lla	t1, fp
	bne	t0, t1, bad
	la	t2, fpp
	ld	t2, 0(t2)
	bne	t0, t2, bad
	la	t3, s0
	beq	t0, t3, bad
	call	s0
	li	t4, 1
	bne	a0, t4, bad
	li	a0, 0
	tail	fin
bad:	li	a0, 1
	li	a7, 93
	ecall

	.globl	fp
	.type	fp,@function
fp:	li	a0, 0
	ret

	.globl	s0
	.type	s0,@function
s0:	li	a0, 1
	ret

fin:	li	a7, 93
	ecall

	.data
	.p2align 3
fpp:	.quad	fp
