# rv64i's program (a64i-signals-1225): rt_sigpending by rv64i's own signals (ENOSYS before): 1 a set of 8 bytes 0, 2 of 9 EINVAL, 3 SIGUSR1
# blocked and sent by tkill is pending, the set's first byte of 4 written 0; 4 tkill of thread 0 and 5 tgkill of group 0 EINVAL (ESRCH
# before). The exit status 0, or the number of the failing step.
# exit: 0
	.text
	.globl	_start
_start:
	addi	sp, sp, -64
	li	s4, 1
	mv	a0, sp
	li	a1, 8
	li	a7, 136
	ecall
	bnez	a0, fail
	li	s4, 2
	mv	a0, sp
	li	a1, 9
	li	a7, 136
	ecall
	li	t0, -22
	bne	a0, t0, fail
	li	s4, 3
	li	t0, 0x200
	sd	t0, 8(sp)
	li	a0, 0
	addi	a1, sp, 8
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	a7, 178
	ecall
	li	a1, 10
	li	a7, 130
	ecall
	li	t0, -1
	sd	t0, 0(sp)
	mv	a0, sp
	li	a1, 4
	li	a7, 136
	ecall
	bnez	a0, fail
	ld	t0, 0(sp)
	li	t1, 0xffffffff00000200
	bne	t0, t1, fail
	li	s4, 4
	li	a0, 0
	li	a1, 0
	li	a7, 130
	ecall
	li	t0, -22
	bne	a0, t0, fail
	li	s4, 5
	li	a0, 0
	li	a1, 1
	li	a2, 0
	li	a7, 131
	ecall
	li	t0, -22
	bne	a0, t0, fail
	li	a0, 0
	li	a7, 94
	ecall
fail:
	mv	a0, s4
	li	a7, 94
	ecall
