# asm-indirect-1225 (doc/core/SPEC.md §44.6): jumps through t0, which is x5, the millicode's link, and no return here, and through t1, to
# labels whose addresses data holds: a table of 64-bit addresses in .data, and one of 32-bit addresses in .rodata whose address lui and addi
# make; a millicode call (jal t0) returns by jr t0 between them. Each round adds a case of the first (1, 2, 4), one of the second (8, 16, 8)
# and the millicode's 1: 7 + 32 + 3
# exit: 42
	.text
	.globl	_start
_start:
	li	s0, 0
	li	s1, 0
1:	la	t2, quads
	slli	t3, s0, 3
	add	t2, t2, t3
	ld	t0, 0(t2)
	jr	t0
.La:	addi	s1, s1, 1
	j	2f
.Lb:	addi	s1, s1, 2
	j	2f
.Lc:	addi	s1, s1, 4
2:	lui	t2, %hi(words)
	addi	t2, t2, %lo(words)
	andi	t3, s0, 1
	slli	t3, t3, 2
	add	t2, t2, t3
	lwu	t1, 0(t2)
	jr	t1
.Ld:	addi	s1, s1, 8
	j	3f
.Le:	addi	s1, s1, 16
3:	jal	t0, milli
	addi	s0, s0, 1
	li	t2, 3
	bne	s0, t2, 1b
	mv	a0, s1
	li	a7, 94
	ecall
milli:	addi	s1, s1, 1
	jr	t0
	.data
	.p2align 3
quads:	.dword	.La, .Lb, .Lc
	.section .rodata
	.p2align 2
words:	.word	.Ld, .Le
