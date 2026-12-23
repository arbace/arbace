# mach-signals-1223 (doc/core/SPEC.md §44.10): SIGUSR2, whose action is the default, is blocked by SIGUSR1's sa_mask, both pending and unblocked
# together: on Linux SIGUSR1's handler runs, and writes its line, before SIGUSR2 ends the program
# exit: 140
# stdout: "handler\n"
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
	li	a0, 0
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 4
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 10
	li	a7, 129
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 5
	la	a0, mypid
	ld	a0, 0(a0)
	li	a1, 12
	li	a7, 129
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 6
	li	a0, 1
	la	a1, set
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s6, 21
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s6
	li	a7, 93
	ecall

handler:	li	a0, 1
	la	a1, line
	li	a2, 8
	li	a7, 64
	ecall
	ret

	.data
	.p2align 3
first:	.quad	handler, 0x4, 0x800
set:	.quad	0xa00
line:	.ascii	"handler\n"
mypid:	.quad	0
