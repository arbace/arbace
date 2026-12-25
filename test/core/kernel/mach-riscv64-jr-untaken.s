# asm-indirect-1225 (doc/core/SPEC.md §44.6): mach-riscv64-jr-shift.s with index 2, a case whose address nothing takes: the jump to it
# traps by name (a machine would add 4), never a jump elsewhere; the index is read from memory, so that no number made in the block is known
# exit: 4
	.text
	.globl	_start
_start:
	lla	s2, .Lc1
	li	s0, 0
	li	s1, 0
1:	lla	t3, idx
	lbu	t1, 0(t3)
	lla	t2, .Lc0
	slli	t1, t1, 3
	add	t0, t2, t1
	jr	t0
	.option	push
	.option	norvc
.Lc0:	addi	s1, s1, 1
	j	2f
.Lc1:	addi	s1, s1, 2
	j	2f
.Lc2:	addi	s1, s1, 4
	j	2f
	.option	pop
2:	addi	s0, s0, 1
	li	t2, 1
	bne	s0, t2, 1b
	mv	a0, s1
	li	a7, 94
	ecall
	.section .rodata
idx:	.byte	2
