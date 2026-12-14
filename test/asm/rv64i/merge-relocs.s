# rv64i's program (RV7's torture triage): clang -O2's pr70460 with +relax: a computed goto's table of label differences in a
# mergeable section (.rodata.cst8, "aM"), each difference across a linker-relaxable call an R_RISCV_ADD32/SUB32 pair. The linker
# takes such a section as a regular one (lld's toRegularSection); before, it refused it (:merge-relocs). The program checks each
# table word against the labels' distance at run time: exit 0, else 1 or 2.
# exit: 0
# stdout: ""
	.option	relax
	.text
	.globl	_start
_start:
	lla	t0, tab
	lw	t1, 0(t0)
	lw	t2, 4(t0)
	lla	t3, .L1
	lla	t4, .L2
	lla	t5, .L3
	sub	t4, t4, t3
	sub	t5, t5, t3
	bne	t1, t4, bad1
	bne	t2, t5, bad2
	li	a0, 0
	j	out
.L1:
	call	f
.L2:
	call	f
.L3:
	nop
bad1:	li	a0, 1
	j	out
bad2:	li	a0, 2
out:	li	a7, 93
	ecall
f:	ret

	.section .rodata.cst8,"aM",@progbits,8
	.p2align 2
tab:	.word	.L2-.L1
	.word	.L3-.L1
