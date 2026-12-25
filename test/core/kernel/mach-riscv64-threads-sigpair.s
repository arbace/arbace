# mach-thread-controls-1226's review (doc/core/SPEC.md §44.11): two threads add 1 to a word 40000 times each by LR and SC, in a program that installs a
# signal's handler (§44.10; no signal comes). In such a program each load and store asks mach$holes, a call, and ci may let the other thread run at a call:
# between the store-conditional's look at its reservation and its store. The reservation is asked again after the call; without that (:held-once) an old
# value goes over all that the other thread has added meanwhile. One more store in every other turn moves the calls against ci's 20000. The exit status: 1 when the
# sum is not 80000
# exit: 0
	.text
	.globl	_start
_start:	la	a1, act
	la	t1, handler
	sd	t1, 0(a1)
	li	t1, 4
	sd	t1, 8(a1)
	sd	zero, 16(a1)
	li	a0, 10
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	li	a0, 0x50f00
	la	a1, stktop
	li	a2, 0
	li	a3, 0
	li	a4, 0
	li	a7, 220
	ecall
	la	s3, shared
	la	s5, done
	li	s1, 40000
	beqz	a0, child
1:	lr.d.aqrl	t3, (s3)
	addi	t3, t3, 1
	sc.d.aqrl	t4, t3, (s3)
	bnez	t4, 1b
	andi	t0, s1, 1
	beqz	t0, 3f
	sd	t3, -16(sp)
3:	addi	s1, s1, -1
	bnez	s1, 1b
2:	li	a7, 124
	ecall
	ld	t0, 0(s5)
	fence	r, rw
	beqz	t0, 2b
	ld	t0, 0(s3)
	li	t1, 80000
	sub	t0, t0, t1
	snez	a0, t0
	li	a7, 94
	ecall

child:	lr.d.aqrl	t3, (s3)
	addi	t3, t3, 1
	sc.d.aqrl	t4, t3, (s3)
	bnez	t4, child
	andi	t0, s1, 1
	beqz	t0, 4f
	sd	t3, -16(sp)
4:	addi	s1, s1, -1
	bnez	s1, child
	li	t0, 1
	fence	rw, w
	sd	t0, 0(s5)
	li	a0, 0
	li	a7, 93
	ecall

handler: ret

	.bss
	.p2align	4
act:	.zero	64
shared:	.zero	8
done:	.zero	8
stk:	.zero	16384
stktop:
