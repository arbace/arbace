# rv64i's program (doc/asm/RISCV64-SURVEY.md, "As built: RV7, the Linux layer"): Linux's signals on riscv64 as rv64i's layer
# delivers them, with no libc: rt_sigaction's riscv64 struct (handler, flags, mask), a signal sent by kill to the process run
# at the ecall's end with a0 the signal, a1 siginfo (si_signo 0, si_code 8: SI_USER 0), a2 the ucontext (a1 + 128), sp the
# frame (a1), the interrupted pc in uc_mcontext's __gregs[0] (ucontext + 176), a0 there the system call's result (0); a register changed in the frame (__gregs[10], a0)
# is the one rt_sigreturn restores; a fault (a load from an unmapped address) delivered with si_addr (siginfo + 16) and si_code
# SEGV_MAPERR (1) and uc's pc the load's, the handler moving uc's pc past it; SA_ONSTACK on the alternate stack sigaltstack set, sigaltstack's
# SS_ONSTACK reported there; a blocked signal kept pending until rt_sigprocmask unblocks it; f0 and fcsr in the frame's D state
# and restored. The exit status 0, or the number
# of the failing step.
# exit: 0
	.text
	.globl	_start
_start:
	# 1: rt_sigaction(SIGUSR1, {h1, SA_SIGINFO, 0}, NULL, 8)
	li	s4, 1
	la	t0, act
	la	t1, h1
	sd	t1, 0(t0)
	li	t1, 4
	sd	t1, 8(t0)
	sd	zero, 16(t0)
	li	a0, 10
	mv	a1, t0
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	# 2: kill(getpid(), SIGUSR1): h1 runs at the ecall's end, sets the flag and the frame's a0 to 77
	li	s4, 2
	li	a7, 172
	ecall
	mv	s1, a0
	li	a1, 10
	li	a7, 129
	ecall
after_kill:
	li	t0, 77
	bne	a0, t0, fail
	la	t0, flag
	ld	t1, 0(t0)
	li	t2, 1
	bne	t1, t2, fail
	# 3: the handler's own checks (h1 stores its failing check's number in bad)
	li	s4, 3
	la	t0, bad
	ld	t1, 0(t0)
	bnez	t1, fail
	# 4: rt_sigaction(SIGSEGV, {h2, SA_SIGINFO, 0}); a load from 0x10 faults, h2 moves the pc past it
	li	s4, 4
	la	t0, act
	la	t1, h2
	sd	t1, 0(t0)
	li	a0, 11
	mv	a1, t0
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	li	t3, 0x10
	li	s2, 5
segv_at:
	ld	s2, 0(t3)
segv_next:
	li	t0, 5
	bne	s2, t0, fail
	la	t0, flag
	ld	t1, 0(t0)
	li	t2, 2
	bne	t1, t2, fail
	la	t0, bad
	ld	t1, 0(t0)
	bnez	t1, fail
	# 5: sigaltstack({altbuf, 0, 8192}, NULL); SIGUSR2 with SA_ONSTACK|SA_SIGINFO by tgkill runs h3 on it
	li	s4, 5
	la	t0, ss
	la	t1, altbuf
	sd	t1, 0(t0)
	sd	zero, 8(t0)
	li	t1, 8192
	sd	t1, 16(t0)
	mv	a0, t0
	li	a1, 0
	li	a7, 132
	ecall
	bnez	a0, fail
	la	t0, act
	la	t1, h3
	sd	t1, 0(t0)
	li	t1, 0x08000004
	sd	t1, 8(t0)
	li	a0, 12
	mv	a1, t0
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	li	a7, 178
	ecall
	mv	a1, a0
	mv	a0, s1
	li	a2, 12
	li	a7, 131
	ecall
	bnez	a0, fail
	la	t0, flag
	ld	t1, 0(t0)
	li	t2, 3
	bne	t1, t2, fail
	la	t0, bad
	ld	t1, 0(t0)
	bnez	t1, fail
	# 6: rt_sigprocmask(SIG_BLOCK, {SIGUSR1}); kill keeps it pending; SIG_UNBLOCK delivers it (h1 again)
	li	s4, 6
	la	t0, set
	li	t1, 0x200
	sd	t1, 0(t0)
	li	a0, 0
	mv	a1, t0
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	bnez	a0, fail
	la	t0, flag
	sd	zero, 0(t0)
	mv	a0, s1
	li	a1, 10
	li	a7, 129
	ecall
	bnez	a0, fail
	la	t0, flag
	ld	t1, 0(t0)
	bnez	t1, fail
	li	a0, 1
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 77
	bne	a0, t0, fail
	la	t0, flag
	ld	t1, 0(t0)
	li	t2, 1
	bne	t1, t2, fail
	# 7: f0-f31 and fcsr in the frame (the D variant: f0 at ucontext + 432, fcsr at + 688) and restored by rt_sigreturn: f0 and
	# frm set, h4 checks the frame's, clobbers both, and they come back
	li	s4, 7
	la	t0, act
	la	t1, h4
	sd	t1, 0(t0)
	li	t1, 4
	sd	t1, 8(t0)
	li	a0, 10
	mv	a1, t0
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	li	t0, 0x400921fb54442d18
	fmv.d.x	ft0, t0
	fsrmi	1
	mv	a0, s1
	li	a1, 10
	li	a7, 129
	ecall
	la	t0, bad
	ld	t1, 0(t0)
	bnez	t1, fail
	fmv.x.d	t1, ft0
	li	t0, 0x400921fb54442d18
	bne	t1, t0, fail
	frcsr	t1
	li	t0, 0x20
	bne	t1, t0, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:
	mv	a0, s4
	li	a7, 93
	ecall

# h1(sig, info, uc): the checks of step 3, the flag 1, the frame's a0 77
h1:
	li	t0, 10
	li	t2, 31
	bne	a0, t0, h1bad
	lw	t1, 0(a1)
	li	t2, 32
	bne	t1, t0, h1bad
	lw	t1, 8(a1)
	li	t2, 33
	bnez	t1, h1bad
	addi	t1, a1, 128
	li	t2, 34
	bne	t1, a2, h1bad
	li	t2, 35
	bne	sp, a1, h1bad
	andi	t1, sp, 15
	li	t2, 36
	bnez	t1, h1bad
	ld	t1, 176(a2)
	li	t2, 37
	beqz	t1, h1bad
	ld	t1, 256(a2)
	li	t2, 38
	bnez	t1, h1bad
	j	h1ok
h1bad:
	la	t0, bad
	sd	t2, 0(t0)
h1ok:
	la	t0, flag
	li	t1, 1
	sd	t1, 0(t0)
	li	t1, 77
	sd	t1, 256(a2)
	ret

# h2(sig, info, uc): SIGSEGV at the load: si_addr 0x10, si_code SEGV_MAPERR; the pc moved past the load (4 bytes)
h2:
	li	t0, 11
	li	t2, 41
	bne	a0, t0, h2bad
	ld	t1, 16(a1)
	li	t0, 0x10
	li	t2, 42
	bne	t1, t0, h2bad
	lw	t1, 8(a1)
	li	t0, 1
	li	t2, 43
	bne	t1, t0, h2bad
	j	h2ok
h2bad:
	la	t0, bad
	sd	t2, 0(t0)
h2ok:
	ld	t1, 176(a2)
	la	t0, segv_at
	li	t2, 44
	bne	t1, t0, h2bad2
	la	t1, segv_next
	sd	t1, 176(a2)
	j	h2done
h2bad2:
	la	t0, bad
	sd	t2, 0(t0)
h2done:
	la	t0, flag
	li	t1, 2
	sd	t1, 0(t0)
	ret

# h3(sig, info, uc): on the alternate stack (altbuf < sp <= altbuf + 8192); sigaltstack(NULL, &old) reports SS_ONSTACK; si_code
# SI_TKILL (-6)
h3:
	mv	s3, ra
	la	t0, altbuf
	li	t2, 51
	bleu	sp, t0, h3bad
	li	t1, 8192
	add	t0, t0, t1
	li	t2, 52
	bgtu	sp, t0, h3bad
	lw	t1, 8(a1)
	li	t0, -6
	li	t2, 53
	bne	t1, t0, h3bad
	li	a0, 0
	la	a1, old
	li	a7, 132
	ecall
	la	t0, old
	lw	t1, 8(t0)
	li	t0, 1
	li	t2, 54
	bne	t1, t0, h3bad
	j	h3ok
h3bad:
	la	t0, bad
	sd	t2, 0(t0)
h3ok:
	la	t0, flag
	li	t1, 3
	sd	t1, 0(t0)
	mv	ra, s3
	ret

# h4(sig, info, uc): f0 and fcsr in the frame, then both clobbered (rt_sigreturn restores them)
h4:
	ld	t1, 432(a2)
	li	t0, 0x400921fb54442d18
	li	t2, 71
	bne	t1, t0, h4bad
	lw	t1, 688(a2)
	li	t0, 0x20
	li	t2, 72
	bne	t1, t0, h4bad
	j	h4ok
h4bad:
	la	t0, bad
	sd	t2, 0(t0)
h4ok:
	fmv.d.x	ft0, zero
	fscsr	zero
	ret

	.data
	.p2align	3
flag:	.dword	0
bad:	.dword	0
act:	.dword	0, 0, 0
set:	.dword	0
ss:	.dword	0, 0, 0
old:	.dword	0, 0, 0
	.bss
	.p2align	4
altbuf:	.zero	8192
