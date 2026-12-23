# CRS23 A5: mach-riscv64-protect.s with an atomic addition to the page above the one given back: rv64i ends with 139 (doc/core/SPEC.md §44.6)
# exit: 139
	.text
	.globl	_start
_start:	li	a0, 0
	li	a1, 0x5000
	li	a2, 3
	li	a3, 0x22
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	mv	s0, a0
	li	s1, 0x1000
	li	s4, 1
	add	a0, s0, s1		# pages 1 to 3
	li	a1, 0x3000
	li	a2, 1
	call	protect
	add	a0, s0, s1
	add	a0, a0, s1		# 2 given back: 1 and 3 are left
	li	a1, 1
	li	a2, 3
	call	protect
	sd	s0, 0(s0)
	li	t0, 0x2ff8
	add	t0, t0, s0
	sd	s0, 0(t0)
	li	t0, 0x4000
	add	t0, t0, s0
	sd	s0, 0(t0)
	li	t0, 0xff8
	add	t0, t0, s0
	sd	s0, 0(t0)
	li	t0, 0x3000
	add	t0, t0, s0
	li	t1, 1
	amoadd.d	zero, t1, (t0)
	li	s4, 2
	addi	a0, s0, 8		# no page's start
	li	a1, 8
	li	a2, 1
	li	a7, 226
	ecall
	li	t0, -22
	bne	a0, t0, fail
	li	s4, 3			# unmapped and mapped again, it may be written
	add	a0, s0, s1
	li	a1, 0x1000
	li	a7, 215
	ecall
	add	a0, s0, s1
	li	a1, 0x1000
	li	a2, 3
	li	a3, 0x32
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	add	t0, s0, s1
	sd	s0, 0(t0)
	li	s4, 4			# all of it
	mv	a0, s0
	li	a1, 0x5000
	li	a2, 3
	call	protect
	li	t0, 0x3000
	add	t0, t0, s0
	sd	s0, 0(t0)
	li	a0, 0
	li	a7, 93
	ecall
protect:
	li	a7, 226
	ecall
	bnez	a0, fail
	ret
fail:	mv	a0, s4
	li	a7, 93
	ecall
