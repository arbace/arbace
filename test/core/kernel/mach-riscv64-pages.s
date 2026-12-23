# CRS23 row 12 (doc/core/SPEC.md §44.6): the permissions together: a page made read-only and read, one with none answers write's EFAULT and is given them back, one given back that mprotect answers ENOMEM, the page before it read-only after all, an atomic addition into it: Linux ends with 139, as the arm64 processor does with mach-arm64-pages.s. rv64i ends with 2: its kernel layer (go/arbace/emu) lets write(2) read a page with no permission, and its mprotect changes nothing before a hole
# exit: 139
	.text
	.globl	_start
_start:	li	s4, 1
	li	a0, 0
	li	a1, 0x3000
	li	a2, 3
	li	a3, 0x22
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	mv	s0, a0
	li	s1, 0x1000
	li	t0, 42
	sd	t0, 0(s0)
	mv	a0, s0			# page 0 read-only, still read
	li	a1, 0x1000
	li	a2, 1
	li	a7, 226
	ecall
	bnez	a0, fail
	ld	t0, 0(s0)
	li	t1, 42
	bne	t0, t1, fail
	li	s4, 2			# page 1 with no permission: write(2) from it is EFAULT
	add	a0, s0, s1
	li	a1, 0x1000
	li	a2, 0
	li	a7, 226
	ecall
	bnez	a0, fail
	li	a0, 1
	add	a1, s0, s1
	li	a2, 8
	li	a7, 64
	ecall
	li	t0, -14
	bne	a0, t0, fail
	li	s4, 3			# given its permissions back, written and read
	add	a0, s0, s1
	li	a1, 0x1000
	li	a2, 3
	li	a7, 226
	ecall
	bnez	a0, fail
	add	t2, s0, s1
	sd	s1, 8(t2)
	ld	t0, 8(t2)
	bne	t0, s1, fail
	li	s4, 4			# page 2 given back: pages 1 and 2 are ENOMEM, and page 1 read-only
	add	a0, t2, s1
	li	a1, 0x1000
	li	a7, 215
	ecall
	bnez	a0, fail
	add	a0, s0, s1
	li	a1, 0x2000
	li	a2, 1
	li	a7, 226
	ecall
	li	t0, -12
	bne	a0, t0, fail
	li	s4, 5
	add	t2, s0, s1
	li	t1, 1
	amoadd.d	zero, t1, (t2)
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s4
	li	a7, 93
	ecall
