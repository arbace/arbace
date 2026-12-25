# asm-large-1225 (doc/core/SPEC.md §46.10): 10,000 sections of their own (orphans: the linker keeps each by its name), a byte of 1 in each, read through a
# table of their addresses: 10,000
# exit: 0
	.text
	.globl	_start
	.macro sec
	.pushsection .s\@,"aw",@progbits
b\@:	.byte	1
	.popsection
	.pushsection dptrs,"aw",@progbits
	.quad	b\@
	.popsection
	.endm
_start:
	lla	s0, __start_dptrs
	lla	s1, __stop_dptrs
	li	a0, 0
1:	beq	s0, s1, 2f
	ld	t0, 0(s0)
	lbu	t0, 0(t0)
	add	a0, a0, t0
	addi	s0, s0, 8
	j	1b
2:	li	t1, 10000
	sub	a0, a0, t1
	snez	a0, a0
	li	a7, 93
	ecall
	.rept	10000
	sec
	.endr
