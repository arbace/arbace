# mach-real-riscv64 (doc/core/SPEC.md §44.13): the calls of musl's realloc of a large block, fdopen and time: mremap from one page to forty, its word
# moved with it and its end written; fcntl's F_SETFD and F_GETFD; clock_gettime. The exit's status is the first that is wrong. The status is
# Linux's rule, not a run's: rv64i answers every mremap ENOMEM (go/arbace/emu/kernel.ae) and ends with 2, and no riscv64 processor is here.
# exit: 0
	.text
	.globl	_start
_start:	li	a0, 0
	li	a1, 4096
	li	a2, 3
	li	a3, 0x22
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	li	s1, 1
	bltz	a0, out
	li	t0, 0x1234567
	sd	t0, 8(a0)
	li	a1, 4096
	li	a2, 163840
	li	a3, 1
	li	a7, 216
	ecall
	li	s1, 2
	bltz	a0, out
	ld	t1, 8(a0)
	bne	t0, t1, out
	li	t2, 163832
	add	t2, t2, a0
	sd	t0, 0(t2)
	ld	t1, 0(t2)
	li	s1, 3
	bne	t0, t1, out
	li	a0, 1
	li	a1, 2
	li	a2, 1
	li	a7, 25
	ecall
	li	s1, 4
	bnez	a0, out
	li	a0, 1
	li	a1, 1
	li	a7, 25
	ecall
	li	s1, 5
	li	t0, 1
	bne	a0, t0, out
	addi	sp, sp, -16
	li	t0, -1
	sd	t0, 8(sp)
	li	a0, 1
	mv	a1, sp
	li	a7, 113
	ecall
	li	s1, 6
	bnez	a0, out
	ld	t0, 8(sp)
	li	t1, 1000000000
	bgeu	t0, t1, out
	li	s1, 0
out:	mv	a0, s1
	li	a7, 93
	ecall
