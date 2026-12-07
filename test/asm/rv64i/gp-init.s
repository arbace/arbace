# rv64i's program (RV7's torture triage; report 614's F1): musl's crt1 sets gp as `lla gp, __global_pointer$` under .option
# norelax with __global_pointer$ weak and hidden, undefined in every object: the linker defines it (lld's addOptionalRegular, .sdata
# + 0x800). RV6 resolved the PC-relative reference to a weak undefined symbol to 0 before consulting the linker's names, so gp was 0.
# The program checks gp against .sdata's address + 0x800 (exit 0), 1 when gp is 0, 2 when it is anything else.
# exit: 0
# stdout: ""
	.text
	.globl	_start
_start:
	.option	push
	.option	norelax
	lla	gp, __global_pointer$
	.option	pop
	beqz	gp, gp_zero
	lla	t0, small
	li	t1, 0x800
	add	t0, t0, t1
	bne	gp, t0, gp_other
	li	a0, 0
	j	out
gp_zero:	li	a0, 1
	j	out
gp_other:	li	a0, 2
out:	li	a7, 93
	ecall

	.section .sdata,"aw",@progbits
	.p2align 3
small:	.quad	42

	.weak	__global_pointer$
	.hidden	__global_pointer$
