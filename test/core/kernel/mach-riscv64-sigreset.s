# mach-signals-1223 (doc/core/SPEC.md §44.10): SIGUSR2, whose action has SA_RESETHAND, is blocked by SIGUSR1's sa_mask, both pending and unblocked
# together. Linux takes the action when it sets the frame up, once SIGUSR1's handler has returned: both handlers run, and SIGUSR2's action is
# SIG_DFL after, its flags kept. Exit 0, or the failing step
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
	la	a1, first
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 3
	li	a0, 12
	la	a1, reset
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 4
	li	a0, 0
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 5
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 10
	li	a7, 129
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 6
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 12
	li	a7, 129
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 7
	li	a0, 1
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 8
	la	t0, log+0
	ld	t0, 0(t0)
	la	t1, want+0
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 9
	la	t0, log+8
	ld	t0, 0(t0)
	la	t1, want+8
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 10
	la	t0, count
	ld	t0, 0(t0)
	la	t1, wantn
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 11
	li	a0, 12
	li	a1, 0
	la	a2, old
	li	a3, 8
	li	a7, 134
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 12
	la	t0, old
	ld	t0, 0(t0)
	la	t1, zero
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 13
	la	t0, old+8
	ld	t0, 0(t0)
	la	t1, reset+8
	ld	t1, 0(t1)
	bne	t0, t1, fail
	li	s6, 14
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
first:	.quad	handler, 0x4, 0x800
reset:	.quad	handler, 0x80000004, 0
old:	.zero	32
set:	.quad	0xa00
zero:	.quad	0
mypid:	.quad	0
want:
	.quad	0x1000000000a
	.quad	0x1000000000c
wantn:	.quad	2
count:	.quad	0
log:	.zero	80
