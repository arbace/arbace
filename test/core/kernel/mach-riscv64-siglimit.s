# mach-signals-1223 (doc/core/SPEC.md §44.10): RLIMIT_SIGPENDING at 0. A real-time signal with a siginfo is refused (EAGAIN: rt_sigqueueinfo, tkill);
# kill's arrives, once however often, without its siginfo; a standard one by tkill arrives without it, by kill with it (__send_signal_locked).
# Then at 2, which counts the queued: here alone, since Linux counts all of the user's and a processor's run would depend on them.
# Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:
	li	s6, 1
	li	a7, 172
	ecall
	la	t0, mypid
	sd	a0, 0(t0)
	li	s6, 2
	li	a0, 10
	la	a1, one
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 3
	li	a0, 12
	la	a1, one
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 4
	li	a0, 34
	la	a1, one
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 5
	li	a0, 0
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 6
	li	a0, 0
	li	a1, 11
	li	a2, 0
	la	a3, lim
	li	a7, 261
	ecall
	li	t0, 0
	bne	a0, t0, fail
	la	t0, zero
	ld	t0, 0(t0)
	la	t1, lim
	sd	t0, 0(t1)
	li	s6, 7
	li	a0, 0
	li	a1, 11
	la	a2, lim
	li	a3, 0
	li	a7, 261
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 8
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	la	a2, i1
	li	a7, 138
	ecall
	li	t0, -11
	bne	a0, t0, fail
	li	s6, 9
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	li	a7, 130
	ecall
	li	t0, -11
	bne	a0, t0, fail
	li	s6, 10
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	li	a7, 129
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 11
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	li	a7, 129
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 12
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 12
	li	a7, 130
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 13
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 10
	li	a7, 129
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 14
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 10
	la	a2, i1
	li	a7, 138
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 15
	li	a0, 1
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 0
	bne	a0, t0, fail
	la	t0, two
	ld	t0, 0(t0)
	la	t1, lim
	sd	t0, 0(t1)
	li	s6, 16
	li	a0, 0
	li	a1, 11
	la	a2, lim
	li	a3, 0
	li	a7, 261
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 17
	li	a0, 0
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 18
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	la	a2, i1
	li	a7, 138
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 19
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	la	a2, i2
	li	a7, 138
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 20
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	la	a2, i2
	li	a7, 138
	ecall
	li	t0, -11
	bne	a0, t0, fail
	li	s6, 21
	li	a0, 1
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 22
	la	t0, log+0
	ld	t0, 0(t0)
	la	t1, want+0
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 23
	la	t0, log+8
	ld	t0, 0(t0)
	la	t1, want+8
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 24
	la	t0, log+16
	ld	t0, 0(t0)
	la	t1, want+16
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 25
	la	t0, log+24
	ld	t0, 0(t0)
	la	t1, want+24
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 26
	la	t0, log+32
	ld	t0, 0(t0)
	la	t1, want+32
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 27
	la	t0, count
	ld	t0, 0(t0)
	la	t1, wantn
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 28
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s6
	li	a7, 93
	ecall

handler:
	lwu	t1, 0(a1)
	lbu	t2, 8(a1)
	slli	t2, t2, 8
	or	t1, t1, t2
	lw	t2, 8(a1)
	bgez	t2, 1f
	lwu	t2, 24(a1)
	slli	t2, t2, 16
	or	t1, t1, t2
1:	lwu	t2, 16(a1)
	la	t0, mypid
	ld	t0, 0(t0)
	bne	t2, t0, 2f
	li	t2, 1
	slli	t2, t2, 40
	or	t1, t1, t2
2:	la	t0, count
	ld	t2, 0(t0)
	addi	t3, t2, 1
	sd	t3, 0(t0)
	slli	t2, t2, 3
	la	t0, log
	add	t0, t0, t2
	sd	t1, 0(t0)
	ret

	.data
	.p2align 3
one:	.quad	handler, 0x4, -1
i1:	.long	0, 0, -1, 0, 77, 0, 1, 0
	.zero	96
i2:	.long	0, 0, -1, 0, 77, 0, 2, 0
	.zero	96
two:	.quad	2
lim:	.zero	16
set:	.quad	0x8000000200000a00
zero:	.quad	0
mypid:	.quad	0
want:
	.quad	0xc
	.quad	0x1000000000a
	.quad	0x22
	.quad	0x1ff22
	.quad	0x2ff22
wantn:	.quad	5
count:	.quad	0
log:	.zero	104
