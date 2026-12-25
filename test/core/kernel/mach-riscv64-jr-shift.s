# asm-indirect-1225 (doc/core/SPEC.md §44.6): a jump through t0 (x5, no return here) to an address a shift makes from a base, cases of 8
# bytes each; the program takes the addresses of the first two (lla), and those alone are the cases: index 0 adds 1, index 1
# adds 2, three rounds 0, 1, 0
# exit: 4
	.text
	.globl	_start
_start:
	lla	s2, .Lc1
	li	s0, 0
	li	s1, 0
1:	andi	t1, s0, 1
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
	li	t2, 3
	bne	s0, t2, 1b
	mv	a0, s1
	li	a7, 94
	ecall
