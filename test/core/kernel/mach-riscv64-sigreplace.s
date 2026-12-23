# crs23-signals-1223 (doc/core/SPEC.md §44.10): riscv64's own sigreplace (arm64's twin, written for riscv64's struct: the handler, the flags,
# the mask at 16, no restorer). One function installs hand1 (SA_SIGINFO and SA_RESTART, mask SIGUSR2), another installs hand2 and gets the old
# action back: hand1, its flags, its mask; a kill runs hand2; the old action installed again from what came back, a kill runs hand1. Then hand1
# with SA_RESETHAND: a kill runs it, and the action asked after is SIG_DFL with sa_flags as they were (kernel/signal.c's get_signal sets only
# sa_handler). Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:	li	s6, 1
	call	one
	bnez	a0, fail
	li	s6, 2
	call	two
	bnez	a0, fail
	la	t0, old
	li	s6, 3
	ld	t1, 0(t0)
	la	t2, hand1
	bne	t1, t2, fail
	li	s6, 4
	ld	t1, 8(t0)
	li	t2, 0x10000004
	bne	t1, t2, fail
	li	s6, 5
	ld	t1, 16(t0)
	li	t2, 0x800
	bne	t1, t2, fail
	li	s6, 6
	call	fire
	la	t0, mark
	ld	t1, 0(t0)
	li	t2, 2
	bne	t1, t2, fail
	li	s6, 7
	la	a1, old
	li	a0, 10
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	call	fire
	la	t0, mark
	ld	t1, 0(t0)
	li	t2, 1
	bne	t1, t2, fail
	li	s6, 8
	la	a1, act
	li	t1, 0x90000004
	sd	t1, 8(a1)
	li	a0, 10
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	la	t0, mark
	sd	zero, 0(t0)
	call	fire
	la	t0, mark
	ld	t1, 0(t0)
	li	t2, 1
	bne	t1, t2, fail
	li	s6, 9
	la	a2, old
	li	a0, 10
	li	a1, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	la	t0, old
	ld	t1, 0(t0)
	bnez	t1, fail
	li	s6, 10
	ld	t1, 8(t0)
	li	t2, 0x90000004
	bne	t1, t2, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s6
	li	a7, 93
	ecall

one:
	la	a1, act
	la	t1, hand1
	sd	t1, 0(a1)
	li	t1, 0x10000004
	sd	t1, 8(a1)
	li	t1, 0x800
	sd	t1, 16(a1)
	li	a0, 10
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	ret

two:
	la	a1, act2
	la	t1, hand2
	sd	t1, 0(a1)
	sd	zero, 8(a1)
	sd	zero, 16(a1)
	la	a2, old
	li	a0, 10
	li	a3, 8
	li	a7, 134
	ecall
	ret

fire:
	li	a7, 172
	ecall
	li	a1, 10
	li	a7, 129
	ecall
	ret

hand1:	la	t0, mark
	li	t1, 1
	sd	t1, 0(t0)
	ret

hand2:	la	t0, mark
	li	t1, 2
	sd	t1, 0(t0)
	ret

	.data
	.p2align 3
act:	.zero	24
act2:	.zero	24
old:	.zero	24
mark:	.zero	8
