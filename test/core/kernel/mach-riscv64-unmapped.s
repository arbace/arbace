# CRS23 row 12 (doc/core/SPEC.md §44.6): mprotect of a page munmap gave back, alone and after a mapped one: ENOMEM, the page before the hole made read-only all the same; then written: Linux ends with 139, as the arm64 processor does with mach-arm64-unmapped.s (mm/mprotect.c is no ISA's). rv64i ends with 0: its kernel layer (go/arbace/emu, AS.Protect) changes nothing when a page is not mapped
# exit: 139
	.text
	.globl	_start
_start:	li	s4, 1
	li	a0, 0
	li	a1, 0x2000
	li	a2, 3
	li	a3, 0x22
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	mv	s0, a0
	li	s1, 0x1000
	add	a0, s0, s1
	li	a1, 0x1000
	li	a7, 215
	ecall
	bnez	a0, fail
	li	s4, 2			# the hole alone
	add	a0, s0, s1
	li	a1, 0x1000
	li	a2, 1
	li	a7, 226
	ecall
	li	t0, -12
	bne	a0, t0, fail
	li	s4, 3			# the page and the hole
	mv	a0, s0
	li	a1, 0x2000
	li	a2, 1
	li	a7, 226
	ecall
	li	t0, -12
	bne	a0, t0, fail
	li	s4, 4			# the page is read-only
	sd	s0, 0(s0)
	li	a0, 0
	li	a7, 93
	ecall
fail:	mv	a0, s4
	li	a7, 93
	ecall
