# crs23-signals-1223 (doc/core/SPEC.md §44.10): riscv64's twin of arm64's sigfpcr: a handler (SA_SIGINFO) that sets fcsr's frm to toward zero
# (1, bits 5-7) in its ucontext (fcsr at 688): Linux gives the program that mode after rt_sigreturn. No cell holds fcsr, so the flat run traps
# by its name (mach$deliver). On Linux: exit 0, or the step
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
	frrm	t0
	li	t1, 1
	bne	t0, t1, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s6
	li	a7, 93
	ecall

handler:
	lw	t0, 688(a2)
	ori	t0, t0, 0x20
	sw	t0, 688(a2)
	ret

	.data
	.p2align 3
act:	.zero	24
