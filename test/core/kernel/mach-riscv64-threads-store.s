# mach-thread-controls-1226's review (doc/core/SPEC.md §44.11): mach-riscv64-threads-loop with a child that never makes a call, a system call or a pair of its
# own while the pairs last: it waits by a loop of no call and stores to the reserved word by a plain store, 32 times between the parent's LR and SC, so
# each SC must fail. The parent finds that the child has run only by what the child's own loop has marked. In the text the child's yield, every
# 10000 backward branches, marks too, before ci's count hands over twice in a row, and hides a loop without its mark; without that yield (:no-yield) and on the
# native road, where what leaves the image counts besides, it does not. The exit status: 1 when an SC passed, 8 besides when the last store is not
# the child's. Nothing is bounded, and no order of the threads changes the answer.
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
	bne	t0, s1, child
	sd	s1, 0(s3)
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
