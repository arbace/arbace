# c-silent-2-1223 (doc/core/SPEC.md §44.10): mach-amd64-sigsetup's twin, riscv64's struct (no restorer). SIGUSR1 (SA_RESETHAND) and SIGUSR2
# pending together: Linux sets up both frames before a handler runs, so in SIGUSR2's, which runs first, SIGUSR1's action is SIG_DFL already, and
# the other handler it gives SIGUSR1 there is not the one that runs: the frame set up has the first. Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:	li	s6, 1
	la	a1, act
	la	t1, handler
	sd	t1, 0(a1)
	li	t1, 1
	slli	t1, t1, 31
	sd	t1, 8(a1)
	sd	zero, 16(a1)
	li	a0, 10
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	la	a1, act
	sd	zero, 8(a1)
	li	a0, 12
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	li	s6, 2
	la	a1, set
	li	t1, 0xa00
	sd	t1, 0(a1)
	li	a0, 0
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	a7, 172
	ecall
	mv	s7, a0
	li	a1, 10
	li	a7, 129
	ecall
	mv	a0, s7
	li	a1, 12
	li	a7, 129
	ecall
	la	a1, set
	li	a0, 1
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	s6, 3
	la	s9, log
	lbu	t1, 0(s9)
	li	t2, 12
	bne	t1, t2, fail
	li	s6, 4
	lbu	t1, 1(s9)
	li	t2, 10
	bne	t1, t2, fail
	li	s6, 5
	lbu	t1, 24(s9)
	bnez	t1, fail
	li	s6, 6
	la	s10, old
	ld	t1, 0(s10)
	bnez	t1, fail
	li	s6, 7
	li	a0, 10
	li	a1, 0
	mv	a2, s10
	li	a3, 8
	li	a7, 134
	ecall
	ld	t1, 0(s10)
	la	t2, other
	bne	t1, t2, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s6
	li	a7, 93
	ecall

handler:
	mv	s8, a0
	la	t0, log
	ld	t1, 16(t0)
	add	t2, t0, t1
	sb	s8, 0(t2)
	addi	t1, t1, 1
	sd	t1, 16(t0)
	li	t2, 12
	bne	s8, t2, 1f
	la	a1, act
	la	t1, other
	sd	t1, 0(a1)
	li	a0, 10
	la	a2, old
	li	a3, 8
	li	a7, 134
	ecall
1:	ret

other:	la	t0, log
	li	t1, 1
	sb	t1, 24(t0)
	ret

	.data
	.p2align 3
act:	.zero	24
set:	.zero	8
log:	.zero	32
old:	.zero	24
