# mach-signals-1223 (doc/core/SPEC.md §44.10): a real-time signal is queued each time it is sent, with its siginfo, a standard one once; Linux takes
# the thread's own first (tkill's 12), then the process's, the lowest number first, each number in its order. Then three of one number under
# SA_NODEFER: three frames, the last set up runs first. Then rt_sigtimedwait takes them. 64 is the last there is. A size that is not 8 is refused. Exit 0, or the failing step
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
	li	a0, 64
	la	a1, one
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 3
	li	a0, 10
	la	a1, one
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 4
	li	a0, 12
	la	a1, one
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 5
	li	a0, 34
	la	a1, one
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 6
	li	a0, 0
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 7
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 64
	la	a2, i1
	li	a7, 138
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 8
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	la	a2, i2
	li	a7, 138
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 9
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	la	a2, i3
	li	a7, 138
	ecall
	li	t0, 0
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
	li	a1, 10
	li	a7, 129
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 12
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 10
	li	a7, 129
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 13
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 12
	li	a7, 130
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 14
	la	a0, got
	li	a1, 8
	li	a7, 136
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 15
	la	t0, got
	ld	t0, 0(t0)
	la	t1, set
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 16
	li	a0, 1
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 17
	la	a0, got
	li	a1, 8
	li	a7, 136
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 18
	la	t0, got
	ld	t0, 0(t0)
	la	t1, zero
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 19
	li	a0, 34
	la	a1, nodefer
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 20
	li	a0, 0
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 21
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	la	a2, i1
	li	a7, 138
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 22
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	la	a2, i2
	li	a7, 138
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 23
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	la	a2, i3
	li	a7, 138
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 24
	li	a0, 1
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 25
	la	t0, log+0
	ld	t0, 0(t0)
	la	t1, want+0
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 26
	la	t0, log+8
	ld	t0, 0(t0)
	la	t1, want+8
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 27
	la	t0, log+16
	ld	t0, 0(t0)
	la	t1, want+16
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 28
	la	t0, log+24
	ld	t0, 0(t0)
	la	t1, want+24
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 29
	la	t0, log+32
	ld	t0, 0(t0)
	la	t1, want+32
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 30
	la	t0, log+40
	ld	t0, 0(t0)
	la	t1, want+40
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 31
	la	t0, log+48
	ld	t0, 0(t0)
	la	t1, want+48
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 32
	la	t0, log+56
	ld	t0, 0(t0)
	la	t1, want+56
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 33
	la	t0, log+64
	ld	t0, 0(t0)
	la	t1, want+64
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 34
	la	t0, count
	ld	t0, 0(t0)
	la	t1, wantn
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 35
	li	a0, 0
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 36
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 64
	la	a2, i1
	li	a7, 138
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 37
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	la	a2, i2
	li	a7, 138
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 38
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 34
	la	a2, i3
	li	a7, 138
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 39
	la	a0, set
	la	a1, out
	la	a2, zero
	li	a3, 8
	li	a7, 137
	ecall
	li	t0, 34
	bne	a0, t0, fail
	li	s6, 40
	la	t0, out+24
	ld	t0, 0(t0)
	la	t1, i2+24
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 41
	la	t0, out+16
	ld	t0, 0(t0)
	la	t1, i2+16
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 42
	la	a0, set
	li	a1, 0
	la	a2, zero
	li	a3, 8
	li	a7, 137
	ecall
	li	t0, 34
	bne	a0, t0, fail
	li	s6, 43
	la	a0, set
	la	a1, out
	li	a2, 0
	li	a3, 8
	li	a7, 137
	ecall
	li	t0, 64
	bne	a0, t0, fail
	li	s6, 44
	la	t0, out+24
	ld	t0, 0(t0)
	la	t1, i1+24
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 45
	la	a0, set
	la	a1, out
	la	a2, zero
	li	a3, 8
	li	a7, 137
	ecall
	li	t0, -11
	bne	a0, t0, fail
	li	s6, 46
	li	a0, 10
	la	a1, one
	li	a2, 0
	li	a3, 4
	li	a7, 134
	ecall
	li	t0, -22
	bne	a0, t0, fail
	li	s6, 47
	li	a0, 0
	la	a1, set
	li	a2, 0
	li	a3, 4
	li	a7, 135
	ecall
	li	t0, -22
	bne	a0, t0, fail
	li	s6, 48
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
nodefer:	.quad	handler, 0x40000004, 0
i1:	.long	0, 0, -1, 0, 77, 0, 1, 0
	.zero	96
i2:	.long	0, 0, -1, 0, 77, 0, 2, 0
	.zero	96
i3:	.long	0, 0, -1, 0, 77, 0, 3, 0
	.zero	96
got:	.quad	0
out:	.zero	128
set:	.quad	0x8000000200000a00
zero:	.quad	0, 0
mypid:	.quad	0
want:
	.quad	0x1000000fa0c
	.quad	0x1000000000a
	.quad	0x2ff22
	.quad	0x3ff22
	.quad	0x10000000022
	.quad	0x1ff40
	.quad	0x3ff22
	.quad	0x2ff22
	.quad	0x1ff22
wantn:	.quad	9
count:	.quad	0
log:	.zero	136
