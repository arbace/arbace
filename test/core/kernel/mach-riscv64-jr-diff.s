# asm-indirect-1225 (doc/core/SPEC.md §44.6): an interpreter's dispatch through t0 (x5, no return here) by a table of differences from the
# table's own address in .text, `.word .Lop - .Ltab`, which the assembler works out alone: the linked file keeps none of their names. The
# program: 5, 3, 4 pushed, add, mul, halt: (3 + 4) * 5
# exit: 35
	.text
	.globl	_start
_start:
	la	s0, code
	addi	sp, sp, -64
	mv	s2, sp
	lla	s3, .Ltab
.Lnext:	lbu	t0, 0(s0)
	addi	s0, s0, 1
	slli	t0, t0, 2
	add	t0, t0, s3
	lw	t0, 0(t0)
	add	t0, t0, s3
	jr	t0
.Lpush:	lb	t1, 0(s0)
	addi	s0, s0, 1
	sd	t1, 0(s2)
	addi	s2, s2, 8
	j	.Lnext
.Ladd:	ld	t1, -16(s2)
	ld	t2, -8(s2)
	add	t1, t1, t2
	j	.Lbin
.Lmul:	ld	t1, -16(s2)
	ld	t2, -8(s2)
	mul	t1, t1, t2
.Lbin:	addi	s2, s2, -8
	sd	t1, -8(s2)
	j	.Lnext
.Lhalt:	ld	a0, -8(s2)
	addi	sp, sp, 64
	li	a7, 94
	ecall
	.p2align 2
.Ltab:	.word	.Lhalt - .Ltab, .Lpush - .Ltab, .Ladd - .Ltab, .Lmul - .Ltab
	.section .rodata
code:	.byte	1, 5, 1, 3, 1, 4, 2, 3, 0
