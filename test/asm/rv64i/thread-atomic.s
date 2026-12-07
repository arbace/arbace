# rv64i's program (RV7): A's atomics between two threads as emu runs them (clone; the threads in turn, a quantum's end an
# exception's return that breaks the reservation): 20000 increments each by an LR/SC loop, amoadd.d and amoadd.w on shared
# counters, the totals exact and some SC failed (a reservation
# broken by the other thread's turn), self-checking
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
	li	a0, 0x50f00
	lla	a1, stack_top
	li	a2, 0
	li	a3, 0
	li	a4, 0
	li	a7, 220
	ecall
	bltz	a0, clonefail
	beqz	a0, child
	jal	work
	lla	t0, done
2:	ld	t1, 0(t0)
	bnez	t1, 3f
	li	a7, 124
	ecall
	j	2b
3:	lla	t0, cnt1
	ld	a0, 0(t0)
	CHECK	a0, 40000, 1
	ld	a0, 8(t0)
	CHECK	a0, 40000, 2
	lw	a0, 16(t0)
	CHECK	a0, 40000, 3
	lla	t0, fails
	ld	a0, 0(t0)
	sltu	a0, zero, a0
	CHECK	a0, 1, 4
	j	pass
clonefail:
	li	a0, 9
	j	fail
child:
	jal	work
	lla	t0, done
	li	t1, 1
	amoswap.d.aqrl	zero, t1, (t0)
	li	a0, 0
	li	a7, 93
	ecall
# work: 20000 times: cnt1 += 1 by an LR/SC loop (each failed SC counted in fails, by amoadd), cnt2 by amoadd.d, cnt3 by amoadd.w
work:
	li	s2, 20000
	lla	s3, cnt1
	li	s5, 1
4:	lr.d.aq	t1, (s3)
	addi	t1, t1, 1
	sc.d.rl	t2, t1, (s3)
	beqz	t2, 5f
	lla	t3, fails
	amoadd.d	zero, s5, (t3)
	j	4b
5:	addi	t3, s3, 8
	amoadd.d	zero, s5, (t3)
	addi	t3, s3, 16
	amoadd.w.aqrl	zero, s5, (t3)
	addi	s2, s2, -1
	bnez	s2, 4b
	ret

	.data
	.p2align	3
cnt1:	.dword	0, 0, 0
done:	.dword	0
fails:	.dword	0
	.bss
	.p2align	4
stack:	.skip	16384
stack_top:
