# c-silent-2-1223 (doc/core/SPEC.md §44.12): mach-amd64-auxids's twin: the auxiliary vector's AT_UID, AT_EUID, AT_GID and AT_EGID are what
# getuid, geteuid, getgid and getegid (174 to 177) answer, and AT_SECURE whether an effective one differs. Lowered with Linux's start (the
# table's :linux-start). The exit's bits: 1 the uid, 2 the euid, 4 the gid, 8 the egid, 16 AT_SECURE; 32 one of the five not in the vector.
# exit: 0
	.text
	.globl	_start
_start:	ld	s0, 0(sp)
	slli	t0, s0, 3
	add	s1, sp, t0
	addi	s1, s1, 16
1:	ld	t0, 0(s1)
	addi	s1, s1, 8
	bnez	t0, 1b
	li	s2, -1
	li	s3, -1
	li	s4, -1
	li	s5, -1
	li	s6, -1
next:	ld	t0, 0(s1)
	ld	t1, 8(s1)
	addi	s1, s1, 16
	beqz	t0, ask
	li	t2, 11
	bne	t0, t2, 2f
	mv	s2, t1
2:	li	t2, 12
	bne	t0, t2, 3f
	mv	s3, t1
3:	li	t2, 13
	bne	t0, t2, 4f
	mv	s4, t1
4:	li	t2, 14
	bne	t0, t2, 5f
	mv	s5, t1
5:	li	t2, 23
	bne	t0, t2, next
	mv	s6, t1
	j	next
ask:	li	s7, 0
	or	t0, s2, s3
	or	t0, t0, s4
	or	t0, t0, s5
	or	t0, t0, s6
	bgez	t0, 1f
	ori	s7, s7, 32
1:	li	a7, 174
	ecall
	mv	s8, a0
	beq	a0, s2, 2f
	ori	s7, s7, 1
2:	li	a7, 175
	ecall
	mv	s9, a0
	beq	a0, s3, 3f
	ori	s7, s7, 2
3:	li	a7, 176
	ecall
	mv	s10, a0
	beq	a0, s4, 4f
	ori	s7, s7, 4
4:	li	a7, 177
	ecall
	mv	s11, a0
	beq	a0, s5, 5f
	ori	s7, s7, 8
5:	xor	t0, s8, s9
	xor	t1, s10, s11
	or	t0, t0, t1
	snez	t0, t0
	beq	t0, s6, 6f
	ori	s7, s7, 16
6:	mv	a0, s7
	li	a7, 93
	ecall
