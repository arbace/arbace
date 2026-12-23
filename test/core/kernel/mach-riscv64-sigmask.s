# crs23-signals-1223 (doc/core/SPEC.md §44.10): riscv64's own sigmask (arm64's twin, written for riscv64's frame): a handler (SA_SIGINFO) that
# adds SIGUSR2 to its ucontext's uc_sigmask (the ucontext's 40): after rt_sigreturn the program's mask holds SIGUSR2 (bit 11), as
# rt_sigprocmask tells. Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:	li	s6, 1
	la	a1, act
	la	t1, handler
	sd	t1, 0(a1)
	li	t1, 4
	sd	t1, 8(a1)
	sd	zero, 16(a1)
	li	a0, 10
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	li	s6, 2
	li	a7, 172
	ecall
	li	a1, 10
	li	a7, 129
	ecall
	bnez	a0, fail
	li	s6, 3
	la	a2, cur
	li	a0, 0
	li	a1, 0
	li	a3, 8
	li	a7, 135
	ecall
	bnez	a0, fail
	li	s6, 4
	la	t0, cur
	ld	t1, 0(t0)
	li	t2, 0x800
	bne	t1, t2, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s6
	li	a7, 93
	ecall

handler:
	ld	t0, 40(a2)
	li	t1, 0x800
	or	t0, t0, t1
	sd	t0, 40(a2)
	ret

	.data
	.p2align 3
act:	.zero	24
cur:	.zero	8
