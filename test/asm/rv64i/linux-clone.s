# rv64i's program (doc/asm/RISCV64-SURVEY.md, "As built: RV7, the Linux layer"): a thread made as musl's pthread_create makes it,
# with no libc: clone(flags, stack, ptid, tls, ctid) in riscv64's order (musl's src/thread/riscv64/clone.s:4-5) with
# CLONE_VM|CLONE_FS|CLONE_FILES|CLONE_SIGHAND|CLONE_THREAD|CLONE_SYSVSEM|CLONE_SETTLS|CLONE_PARENT_SETTID|CLONE_CHILD_CLEARTID:
# the child starts on the given stack with a0 0 and tp the given tls (musl's __set_thread_area.s: tp is the thread pointer), its
# id stored at ptid (the parent's result) and gettid's; the parent waits on ctid by futex until the child's exit clears it. The
# exit status 0, or the number of the failing step.
# exit: 0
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
	sd	t0, 0(a4)
	li	a7, 220
	ecall
	beqz	a0, child
	blt	a0, zero, fail
	mv	s1, a0
	la	t0, ptid
	lw	t1, 0(t0)
	bne	t1, s1, fail
	# 2: futex(ctid, FUTEX_WAIT, value) until the child's exit clears ctid (CLONE_CHILD_CLEARTID) and wakes it
	li	s4, 2
wait:
	la	a0, ctid
	lw	a2, 0(a0)
	beqz	a2, waited
	li	a1, 0
	li	a3, 0
	li	a7, 98
	ecall
	j	wait
waited:
	# 3: the child's checks: tp the tls, a0 0, sp the stack, gettid its id
	li	s4, 3
	la	t0, seen
	ld	t1, 0(t0)
	li	t2, 1
	bne	t1, t2, fail
	la	t0, ctid_seen
	ld	t1, 0(t0)
	bne	t1, s1, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:
	mv	a0, s4
	li	a7, 94
	ecall

child:
	la	t0, tlsblk
	bne	tp, t0, cbad
	la	t0, stktop
	bne	sp, t0, cbad
	li	a7, 178
	ecall
	la	t0, ctid_seen
	sd	a0, 0(t0)
	la	t0, seen
	li	t1, 1
	sd	t1, 0(t0)
	li	a0, 0
	li	a7, 93
	ecall
cbad:
	la	t0, seen
	li	t1, 9
	sd	t1, 0(t0)
	li	a0, 0
	li	a7, 93
	ecall

	.data
	.p2align	3
ptid:	.dword	0
ctid:	.dword	0
seen:	.dword	0
ctid_seen:	.dword	0
tlsblk:	.dword	0, 0
	.bss
	.p2align	4
stk:	.zero	8192
stktop:
