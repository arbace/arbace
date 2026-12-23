# crs23-signals-1223 (doc/core/SPEC.md §44.10): riscv64's own sigdefer (arm64's twin, written for riscv64's struct: the handler, the flags, the
# mask at 16, no restorer). SIGUSR1's handler sends SIGUSR1 again at its first run. Without SA_NODEFER the second is held until rt_sigreturn: two
# runs, never nested (deepest 1); with SA_NODEFER it runs inside the first (deepest 2). Exit 0, or the failing step
# exit: 0
	.text
	.globl	_start
_start:	li	s6, 1
	li	s7, 0
	call	install
	bnez	a0, fail
	call	fire
	li	s6, 2
	la	t0, runs
	ld	t1, 0(t0)
	li	t2, 2
	bne	t1, t2, fail
	li	s6, 3
	ld	t1, 16(t0)
	li	t2, 1
	bne	t1, t2, fail
	li	s6, 4
	sd	zero, 0(t0)
	sd	zero, 8(t0)
	sd	zero, 16(t0)
	li	s7, 0x40000000
	call	install
	bnez	a0, fail
	call	fire
	li	s6, 5
	la	t0, runs
	ld	t1, 0(t0)
	li	t2, 2
	bne	t1, t2, fail
	li	s6, 6
	ld	t1, 16(t0)
	bne	t1, t2, fail
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s6
	li	a7, 93
	ecall

install:
	la	a1, act
	la	t1, handler
	sd	t1, 0(a1)
	sd	s7, 8(a1)
	sd	zero, 16(a1)
	li	a0, 10
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	ret

fire:
	li	a7, 172
	ecall
	li	a1, 10
	li	a7, 129
	ecall
	ret

handler:
	la	t0, runs
	ld	t1, 0(t0)
	addi	t1, t1, 1
	sd	t1, 0(t0)
	ld	t2, 8(t0)
	addi	t2, t2, 1
	sd	t2, 8(t0)
	ld	t3, 16(t0)
	ble	t2, t3, 1f
	sd	t2, 16(t0)
1:	li	t4, 1
	bne	t1, t4, 2f
	li	a7, 172
	ecall
	li	a1, 10
	li	a7, 129
	ecall
	la	t0, runs
2:	ld	t2, 8(t0)
	addi	t2, t2, -1
	sd	t2, 8(t0)
	ret

	.data
	.p2align 3
act:	.zero	24
runs:	.zero	24
