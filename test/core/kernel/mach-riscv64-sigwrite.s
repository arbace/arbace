# crs23-signals-1223 (doc/core/SPEC.md §44.10): a handler of SIGUSR1 that kill sends the program itself changes two registers in its ucontext
# (musl's mcontext_t: x1 ... x31 from 184), a0, the result of kill, to 77 and s4 to 99; the return to the kernel's restorer gives the program both. s5,
# which the handler changes itself and not in the context, is the program's again. The exit status 0, or the number of the failing step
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
	li	s4, 5
	li	s5, 6
	li	a1, 10
	li	a7, 129
	ecall
	li	t0, 77
	bne	a0, t0, fail
	li	s6, 3
	li	t0, 99
	bne	s4, t0, fail
	li	s6, 4
	li	t0, 6
	bne	s5, t0, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s6
	li	a7, 93
	ecall

handler:
	li	t0, 77
	sd	t0, 256(a2)
	li	t0, 99
	sd	t0, 336(a2)
	li	s5, 55
	ret

	.data
	.p2align 3
act:	.zero	24
