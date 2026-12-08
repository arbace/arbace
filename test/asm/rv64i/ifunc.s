# rv64i's program (RV9's IFUNC, doc/asm/RISCV64-SURVEY.md "As built: RV9's IFUNC"): an STT_GNU_IFUNC resolved at run time. The
# linker gives `pick` an IPLT entry and an R_RISCV_IRELATIVE in .rela.dyn between __rela_iplt_start and __rela_iplt_end; the
# program applies them first, as a static libc's startup does (glibc's csu/libc-start.c, apply_irel: each relocation's resolver,
# its addend, called and its result stored at its offset; musl 1.2.6 has no IFUNC support and Linux applies none). The resolver
# picks impl_b by reading `choice` at run time; pick is then called through its IPLT entry (`call`) and through its canonical
# address (`la`: the entry's, a direct reference), each returning 21, summed: the exit status 42 is the verdict.
# exit: 42
# stdout: ""
	.text
	.globl	_start
_start:
	la	s0, __rela_iplt_start
	la	s1, __rela_iplt_end
1:	bgeu	s0, s1, 3f
	lwu	t0, 8(s0)
	li	t1, 58			# R_RISCV_IRELATIVE
	bne	t0, t1, 9f
	ld	t2, 16(s0)		# the resolver
	jalr	ra, 0(t2)
	ld	t3, 0(s0)		# the .got.plt slot
	sd	a0, 0(t3)
	addi	s0, s0, 24
	j	1b
3:	call	pick
	mv	s2, a0
	la	t4, pick
	jalr	ra, 0(t4)
	add	a0, a0, s2
	li	a7, 94
	ecall
9:	li	a0, 1
	li	a7, 94
	ecall

	.globl	pick
	.type	pick, @gnu_indirect_function
pick:
	la	t0, choice
	lw	t0, 0(t0)
	la	a0, impl_a
	beqz	t0, 2f
	la	a0, impl_b
2:	ret

impl_a:	li	a0, 1
	ret
impl_b:	li	a0, 21
	ret

	.data
choice:	.word	1
