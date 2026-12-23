# crs23-signals-1223 (doc/core/SPEC.md §44.10): a handler of SIGUSR1 (SA_SIGINFO) that kill sends the program itself reads one register and
# the pc through its ucontext (musl's mcontext_t: the pc at 176, x1 ... x31 after it): s3 as the program set it, the address after the ecall;
# a0, a1 and a2 the signal, its siginfo (si_signo 10) and the ucontext 128 bytes above it. The exit status 0, or the number of the failing step
# exit: 0
	.text
	.globl	_start
_start:	li	s6, 1
	la	t0, act
	la	t1, handler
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
	li	s6, 2
	li	a7, 172
	ecall
	li	s3, 0x12345a5a
	li	a1, 10
	li	a7, 129
	ecall
after:	bnez	a0, fail
	la	t2, seen
	li	s6, 3
	ld	t0, 0(t2)
	bne	t0, s3, fail
	li	s6, 4
	ld	t0, 8(t2)
	la	t1, after
	bne	t0, t1, fail
	li	s6, 5
	ld	t0, 16(t2)
	li	t1, 1
	bne	t0, t1, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s6
	li	a7, 93
	ecall

handler:
	la	t2, seen
	ld	t0, 328(a2)
	sd	t0, 0(t2)
	ld	t0, 176(a2)
	sd	t0, 8(t2)
	# the arguments: the signal, si_signo, the ucontext 128 bytes above the siginfo
	li	t3, 0
	li	t1, 10
	bne	a0, t1, 1f
	lw	t0, 0(a1)
	bne	t0, t1, 1f
	addi	t0, a1, 128
	bne	t0, a2, 1f
	li	t3, 1
1:	sd	t3, 16(t2)
	ret

	.data
	.p2align 3
act:	.zero	24
seen:	.zero	24
