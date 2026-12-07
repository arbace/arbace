# rv64i's program (RV7): the branches, jal and jalr (the link, bit 0 cleared, rd = rs1), call and tail, a long branch and a
# relaxed c.j (the assembler's relaxation, over .skip), self-checking
# exit: 0
# stdout: "ok\n"
# with: lib/check.s
# CHECK REG, VALUE, N: check N fails (lib/check.s's fail: "FAIL N", exit N) unless REG holds VALUE; t5 used
	.macro	CHECK reg, val, n
	li	t5, \val
	beq	\reg, t5, 1f
	li	a0, \n
	j	fail
1:
	.endm
	.text
	.globl	_start
_start:
	li	s0, 0
	li	a0, 1
	li	a1, 2
	li	a2, -1
	beq	a0, a1, 2f
	ori	s0, s0, 1
2:	bne	a0, a1, 3f
	ori	s0, s0, 2
3:	blt	a2, a0, 4f
	ori	s0, s0, 4
4:	bltu	a2, a0, 5f
	ori	s0, s0, 8
5:	bge	a0, a2, 6f
	ori	s0, s0, 16
6:	bgeu	a0, a2, 7f
	ori	s0, s0, 32
7:	bge	a0, a0, 8f
	ori	s0, s0, 64
8:	bgeu	a2, a2, 9f
	ori	s0, s0, 128
9:	CHECK	s0, 41, 1
	blt	a0, a0, 2f
	bltu	a0, a1, 3f
2:	li	a0, 2
	j	fail
3:	lla	t0, back1
	jal	ra, sub1
back1:	sub	a3, ra, t0
	CHECK	a3, 0, 3
	CHECK	a4, 11, 4
	lla	t1, sub2
	addi	t1, t1, 1
	jalr	ra, 0(t1)
	CHECK	a4, 22, 5
	lla	t1, sub1
	addi	t1, t1, -8
	jalr	ra, 8(t1)
	CHECK	a4, 11, 6
	lla	t1, sub3
	jalr	t1, 0(t1)
back3:	lla	t0, back3
	sub	a3, t1, t0
	CHECK	a3, 0, 7
	call	sub2
	CHECK	a4, 22, 8
	call	tailer
	CHECK	a4, 11, 9
	li	a0, 0
	beqz	a0, far
	li	a0, 10
	j	fail
	.skip	5000
far:	j	farj
	li	a0, 11
	j	fail
	.skip	3000
farj:	jal	x0, done
	li	a0, 12
	j	fail
done:	j	pass
sub1:	li	a4, 11
	ret
sub2:	li	a4, 22
	jr	ra
sub3:	jr	t1
tailer:	tail	sub1
