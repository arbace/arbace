# mach-thread-controls-1226 (doc/core/SPEC.md §44.11): a call within an instruction between a pair. Each fmadd.d is a call of the program's own
# function in the lowered text (mach$fma64), where ci may let the other thread run; a child stores to the reserved word by a plain store in a loop of no
# call, so a store-conditional must fail when the child has run since its load-reserved. 4,000 pairs with 64 fmadd.d between each: 256,000 calls, ci's
# 20,000 of them many times over. The word read again before the store-conditional says whether the child has stored: such a pair must not pass. The
# exit status is 1 when one did; no order of the threads changes the right answer. fa0 is stored at the end, so that no fmadd.d is left out.
# exit: 0
	.text
	.globl	_start
_start:	li	a0, 0x50f00		# CLONE_VM|FS|FILES|SIGHAND|THREAD|SYSVSEM
	la	a1, stktop
	li	a2, 0
	li	a3, 0
	li	a4, 0
	li	a7, 220
	ecall
	la	s3, shared
	li	s1, 4000
	li	t0, 1
	fcvt.d.l	fa0, t0
	fcvt.d.l	fa1, t0
	fcvt.d.l	fa2, t0
	li	s0, 0
	beqz	a0, child
3:	lr.d.aqrl	t3, (s3)
	.rept	64
	fmadd.d	fa0, fa1, fa2, fa0
	.endr
	ld	t0, 0(s3)
	sc.d.aqrl	t4, t3, (s3)
	bnez	t4, 2f
	beq	t0, t3, 2f
	li	s0, 1
2:	addi	s1, s1, -1
	bnez	s1, 3b
	la	t0, sum
	fsd	fa0, 0(t0)
	mv	a0, s0
	li	a7, 94
	ecall
child:	addi	s0, s0, 1
	sd	s0, 0(s3)
	j	child

	.bss
	.p2align	4
shared:	.zero	8
sum:	.zero	8
stk:	.zero	16384
stktop:
