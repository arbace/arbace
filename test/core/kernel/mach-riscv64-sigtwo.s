# crs23-signals-1223 (doc/core/SPEC.md §44.10): riscv64's own sigtwo (arm64's twin, written for riscv64's struct: the handler, the flags, the
# mask at 16, no restorer). SIGUSR1 and SIGUSR2 pending together (both blocked, both sent, then both unblocked by one rt_sigprocmask): Linux
# sets up SIGUSR1's frame, then SIGUSR2's on it, so SIGUSR2's handler runs first, with SIGUSR1 blocked while it runs, and SIGUSR1's after;
# at the end the mask is the program's again, empty. Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:	li	s6, 1
	la	a1, act
	la	t1, handler
	sd	t1, 0(a1)
	sd	zero, 8(a1)
	sd	zero, 16(a1)
	li	a0, 10
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	la	a1, act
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
	la	t0, log
	lbu	t1, 0(t0)
	li	t2, 12
	bne	t1, t2, fail
	li	s6, 4
	lbu	t1, 1(t0)
	li	t2, 10
	bne	t1, t2, fail
	li	s6, 5
	ld	t1, 8(t0)
	andi	t1, t1, 0x200
	beqz	t1, fail
	li	s6, 6
	la	a2, cur
	li	a0, 0
	li	a1, 0
	li	a3, 8
	li	a7, 135
	ecall
	la	t0, cur
	ld	t1, 0(t0)
	bnez	t1, fail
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
	li	a0, 0
	li	a1, 0
	addi	a2, t0, 8
	li	a3, 8
	li	a7, 135
	ecall
1:	ret

	.data
	.p2align 3
act:	.zero	24
set:	.zero	8
log:	.zero	24
cur:	.zero	8
