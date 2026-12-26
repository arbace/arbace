# CRS23 row 36 (doc/core/SPEC.md §44.11): mach-arm64-threads-loop in riscv64's words, mach-riscv64-threads-pair's third way in one function, with no call between
# any pair: another thread stores to the reserved word between LR and SC, 32 times, while the parent waits by a loop of no call, so each SC must fail. 8191
# calls before each pair move ci's count (20000 calls and backward branches) against the lowered text's (10000 backward branches), so that ci's switch comes first
# in some. The exit status: 1 when an SC passed, 8 besides when the child's stores are not all there. Nothing is bounded, and no order of the threads changes the answer.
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
	la	s4, go
	la	s5, done
	li	s1, 1			# the pair's number
	beqz	a0, child
	li	s0, 0
3:	li	a0, 12
	jal	tree
	lr.d.aqrl	t3, (s3)
	addi	t3, t3, 1
	sd	s1, 0(s4)
1:	ld	t0, 0(s5)
	fence	r, rw
	bne	t0, s1, 1b
	sc.d.aqrl	t4, t3, (s3)
	bnez	t4, 2f
	li	s0, 1
2:	addi	s1, s1, 1
	li	t0, 33
	bne	s1, t0, 3b
	ld	t0, 0(s3)
	li	t1, 32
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
	li	t0, 33
	bne	s1, t0, child
	li	a0, 0
	li	a7, 93
	ecall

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
