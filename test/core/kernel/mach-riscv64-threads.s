# CRS23 row 36 (doc/core/SPEC.md §44.11): a thread made as musl's pthread_create makes it, clone in riscv64's order with
# CLONE_VM|CLONE_FS|CLONE_FILES|CLONE_SIGHAND|CLONE_THREAD|CLONE_SYSVSEM|CLONE_SETTLS|CLONE_PARENT_SETTID|CLONE_CHILD_CLEARTID: the child on
# its stack with tp its block, which waits for the parent by a loop that makes no system call; both count to 30000 through a call, each
# adding one to a shared word by LR/SC as often; the parent waits on ctid by futex for the child's exit. The exit status 0, or the failing step's
# exit: 0
# stdout: "ok\n"
	.text
	.globl	_start
_start:
	# 1: clone; the parent gets the child's id, also at ptid
	li	s4, 1
	li	a0, 0x3d0f00
	la	a1, stktop
	la	a2, ptid
	la	a3, tlsblk
	la	a4, ctid
	li	t0, 1
	sw	t0, 0(a4)
	li	a7, 220
	ecall
	beqz	a0, child
	blt	a0, zero, fail
	mv	s1, a0
	# 2: sched_yield lets the child run, which waits for ping by a loop of no system call; then ping
	li	s4, 2
	li	a7, 124
	ecall
	la	t0, ping
	li	t1, 1
	sd	t1, 0(t0)
	# 3: the parent's count
	li	s4, 3
	jal	work
	li	t0, 30000
	bne	s2, t0, fail
	# 4: futex(ctid, FUTEX_WAIT, value) until the child's exit clears ctid (CLONE_CHILD_CLEARTID) and wakes it
	li	s4, 4
wait:	la	a0, ctid
	lw	a2, 0(a0)
	beqz	a2, 3f
	li	a1, 0
	li	a3, 0
	li	a7, 98
	ecall
	j	wait
	# 5: the child's tp and sp; 6: its count; 7: the shared word; 8: its id at ptid; 9: ping seen
3:	li	s4, 5
	la	t0, seen
	ld	t1, 0(t0)
	li	t2, 1
	bne	t1, t2, fail
	li	s4, 6
	la	t0, ccount
	ld	t1, 0(t0)
	li	t2, 30000
	bne	t1, t2, fail
	li	s4, 7
	la	t0, shared
	ld	t1, 0(t0)
	li	t2, 60000
	bne	t1, t2, fail
	li	s4, 8
	la	t0, ptid
	lw	t1, 0(t0)
	bne	t1, s1, fail
	li	s4, 9
	la	t0, pinged
	ld	t1, 0(t0)
	li	t2, 1
	bne	t1, t2, fail
	li	a0, 1
	la	a1, okmsg
	li	a2, 3
	li	a7, 64
	ecall
	li	a0, 0
	li	a7, 94
	ecall
fail:	mv	a0, s4
	li	a7, 94
	ecall

	# the child: tp its block and sp its stack seen; ping awaited by a loop of no system call and no bound (a bound is a wall-clock guess on a
	# processor: at load 21 on 8 cores, 10000000 turns ran out in 15 runs of 200 on arm64; and a cost on the evaluator: 100000000 turns took about
	# 50 s of its 60 under :no-yield). The evaluator lets the parent run within one budget (10000 backward branches); under :no-yield, ci's
	# own count of them off, nothing does, and the run ends by ci's named fault, 142, whatever the load. Then its count, then its
	# exit alone
child:	li	t1, 9
	la	t0, tlsblk
	bne	tp, t0, 4f
	la	t0, stktop
	bne	sp, t0, 4f
	li	t1, 1
4:	la	t0, seen
	sd	t1, 0(t0)
	la	t0, ping
1:	ld	t2, 0(t0)
	beqz	t2, 1b
	li	t3, 1
3:	la	t0, pinged
	sd	t3, 0(t0)
	jal	work
	la	t0, ccount
	sd	s2, 0(t0)
	li	a0, 0
	li	a7, 93
	ecall

# work: s2 counted to 30000 through a call of bump, and the shared word one more each time by an LR/SC loop
work:	addi	sp, sp, -16
	sd	ra, 8(sp)
	li	s2, 0
	li	s3, 30000
	la	s5, shared
5:	mv	a0, s2
	jal	bump
	mv	s2, a0
6:	lr.d	t1, (s5)
	addi	t1, t1, 1
	sc.d	t2, t1, (s5)
	bnez	t2, 6b
	addi	s3, s3, -1
	bnez	s3, 5b
	ld	ra, 8(sp)
	addi	sp, sp, 16
	ret
bump:	addi	a0, a0, 1
	ret

	.data
	.p2align	3
ptid:	.dword	0
ctid:	.dword	0
seen:	.dword	0
ping:	.dword	0
pinged:	.dword	0
ccount:	.dword	0
shared:	.dword	0
tlsblk:	.dword	0, 0
okmsg:	.ascii	"ok\n"
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
