# CRS23 A5: pages of the program's own made read-only and given back, by parts; one unmapped, mapped anew over, or given back with the
# heap's end is written again; a protection of nothing keeps nothing, and one that begins at no page's start is refused (doc/core/SPEC.md §44.6)
# exit: 0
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
	li	s4, 5			# nothing protected: a store across the place
	add	a0, s0, s1
	li	a1, 0
	li	a2, 1
	call	protect
	add	t0, s0, s1
	sd	s0, -4(t0)
	li	s4, 6			# mapped anew over a page made read-only
	mv	a0, s0
	li	a1, 0x2000
	li	a2, 1
	call	protect
	mv	a0, s0
	li	a1, 0x1000
	li	a2, 3
	li	a3, 0x32
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	sd	s0, 8(s0)
	li	s4, 7			# the heap's page made read-only, its end put below it and up again
	li	a0, 0
	li	a7, 214
	ecall
	add	a0, a0, s1
	addi	a0, a0, -1
	neg	t0, s1
	and	s2, a0, t0
	call	grown
	add	a0, s2, s1
	li	a1, 0x1000
	li	a2, 1
	call	protect
	mv	a0, s2
	li	a7, 214
	ecall
	bne	a0, s2, fail
	call	grown
	add	t0, s2, s1
	sd	s0, 0(t0)
	li	a0, 0
	li	a7, 93
	ecall
grown:	li	t0, 0x4000
	add	a0, s2, t0
	li	a7, 214
	ecall
	add	t0, s2, t0
	bne	a0, t0, fail
	ret
protect:
	li	a7, 226
	ecall
	bnez	a0, fail
	ret
fail:	mv	a0, s4
	li	a7, 93
	ecall
