# CRS23 row 36 (doc/core/SPEC.md §44.11): mach-arm64-threads-pair in riscv64's words: another thread stores to the reserved word between LR and SC,
# in every one of 34 pairs, so each SC must fail (the store takes the reservation). The parent reserves the word, tells the child (go), and
# waits for its store (done) between the pair, in one of three ways, each a way threads change hands on the evaluator:
#   1: calls alone, 32767 of them in straight recursion: ci's own switch at a call (every 20000 calls); no backward branch, no system call
#   2: a pause-like hint: the lowered text's yield
#   4: a function of one loop of no call, 32 times, 8191 calls before each pair: ci's switch at a backward branch (every 20000 calls and backward branches together) or the lowered
#      text's yield (every 10000 backward branches), whichever comes first; the calls before move the one against the other, so that each comes first in some
# The exit status is the sum of the ways in which an SC passed, 8 besides when the child's stores are not all there. The child waits by
# sched_yield, stores, and is done; nothing is bounded, and no order of the threads or their speed changes the answer.
# exit: 0
	.text
	.globl	_start
_start:	li	t0, 2			# a backward branch: the first one or store-conditional of a program spends the text's budget, 0 until then, and
0:	addi	t0, t0, -1		# yields, which would drop the first pair's reservation whatever way 1 does
	bnez	t0, 0b
	li	a0, 0x50f00		# CLONE_VM|FS|FILES|SIGHAND|THREAD|SYSVSEM
	la	a1, stktop
	li	a2, 0
	li	a3, 0
	li	a4, 0
	li	a7, 220
	ecall
	la	s3, shared
	la	s4, go
	la	s5, done
	li	s1, 1			# the pair's number
	beqz	a0, child
	li	s0, 0			# the ways that failed

	lr.d.aqrl	t3, (s3)	# 1: calls
	addi	t3, t3, 1
	sd	s1, 0(s4)
1:	li	a0, 14
	jal	tree
	ld	t0, 0(s5)
	fence	r, rw
	bne	t0, s1, 1b
	sc.d.aqrl	t4, t3, (s3)
	bnez	t4, 2f
	ori	s0, s0, 1
2:	addi	s1, s1, 1

	lr.d.aqrl	t3, (s3)	# 2: the hint
	addi	t3, t3, 1
	sd	s1, 0(s4)
1:	pause
	ld	t0, 0(s5)
	fence	r, rw
	bne	t0, s1, 1b
	sc.d.aqrl	t4, t3, (s3)
	bnez	t4, 2f
	ori	s0, s0, 2
2:	addi	s1, s1, 1

3:	li	a0, 12			# 4: a loop of no call, in a function
	jal	tree
	lr.d.aqrl	t3, (s3)
	addi	t3, t3, 1
	sd	s1, 0(s4)
	jal	spin
	sc.d.aqrl	t4, t3, (s3)
	bnez	t4, 2f
	ori	s0, s0, 4
2:	addi	s1, s1, 1
	li	t0, 35
	bne	s1, t0, 3b

	ld	t0, 0(s3)
	li	t1, 34
	beq	t0, t1, 4f
	ori	s0, s0, 8
4:	mv	a0, s0
	li	a7, 94
	ecall

child:	ld	t0, 0(s4)
	fence	r, rw
	beq	t0, s1, 6f
	li	a7, 124
	ecall
	j	child
6:	lr.d.aqrl	t3, (s3)
	addi	t3, t3, 1
	sc.d.aqrl	t4, t3, (s3)
	bnez	t4, 6b
	fence	rw, w
	sd	s1, 0(s5)
	addi	s1, s1, 1
	li	t0, 35
	bne	s1, t0, child
	li	a0, 0
	li	a7, 93
	ecall

# spin: until the child's store is there
spin:	ld	t0, 0(s5)
	fence	r, rw
	bne	t0, s1, spin
	ret

# tree: 2^(a0+1)-1 calls, itself one, and no backward branch; a0 and ra alone are written
tree:	beqz	a0, 1f
	addi	sp, sp, -16
	sd	ra, 8(sp)
	addi	a0, a0, -1
	sd	a0, 0(sp)
	jal	tree
	ld	a0, 0(sp)
	jal	tree
	ld	ra, 8(sp)
	addi	sp, sp, 16
1:	ret

	.data
	.p2align	3
shared:	.dword	0
go:	.dword	0
done:	.dword	0
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
