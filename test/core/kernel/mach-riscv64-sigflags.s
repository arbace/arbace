# riscv-ordinary-1225 (doc/core/SPEC.md §44.10): rt_sigaction keeps only the flags Linux knows (kernel/signal.c's do_sigaction, since 5.11:
# sa_flags &= UAPI_SA_FLAGS), so a program finds out which it has. SIGUSR1's action is given SA_SIGINFO | SA_RESTART with 0x04000000
# (x86's and arm64's SA_RESTORER, which riscv64's asm-generic flags do not define) and SA_UNSUPPORTED (0x400, the bit kept for that
# question); the old action read back has SA_SIGINFO | SA_RESTART alone, 0x10000004. Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:
	li	s6, 1
	li	a0, 10
	la	a1, act
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	li	s6, 2
	li	a0, 10
	li	a1, 0
	la	a2, old
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	li	s6, 3
	la	t0, old
	ld	t1, 8(t0)
	li	t2, 0x10000004
	bne	t1, t2, fail
	li	s6, 4
	ld	t1, 0(t0)
	la	t2, handler
	bne	t1, t2, fail
	li	a0, 0
	li	a7, 94
	ecall
fail:	mv	a0, s6
	li	a7, 94
	ecall
handler:
	ret
	.data
	.p2align 3
act:	.dword	handler, 0x14000404, 0
old:	.dword	0, 0, 0
