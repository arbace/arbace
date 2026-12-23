# mach-auxv-1223 (doc/core/SPEC.md §44.12): the auxiliary vector a static executable finds after its environment, read as musl's start
# reads it. Lowered with Linux's start (the table's :linux-start), the vector after argv's and the environment's ends. Each entry of the
# kinds the lowering puts is printed in its order, one line: its kind, and its value where it is no address of the stack (AT_HWCAP masked
# to the bits the table has meanings for, the letters I M A F D C; the euid and the egid as their difference from the uid and the gid; AT_PHDR
# and AT_ENTRY are the executable's own addresses, the same on every run; AT_RANDOM and AT_EXECFN, the stack's, the kind alone). Run
# with an argument, it prints the other kinds too (the processor's own, for the pack): their values except AT_SYSINFO_EHDR's,
# AT_PLATFORM's and AT_BASE_PLATFORM's, addresses.
# Without the vector (the start before mach-auxv), the first entry read is AT_NULL: "0" alone.
# exit: 0
# stdout: "10 112d\n6 1000\n11 64\n3 10040\n4 38\n5 5\n7 0\n8 0\n9 11158\nb\nc 0\nd\ne 0\n17 0\n19\n1f\n0\n"
	.text
	.globl	_start
_start:
	ld	s0, 0(sp)
	slli	t0, s0, 3
	add	s1, sp, t0
	addi	s1, s1, 16
1:	ld	t0, 0(s1)
	addi	s1, s1, 8
	bnez	t0, 1b
	li	t0, 1
	sgt	s2, s0, t0
	la	s3, buf
	li	s4, 0
	li	s5, 0
next:	ld	s6, 0(s1)
	ld	s7, 8(s1)
	addi	s1, s1, 16
	beqz	s6, done
	li	t0, 16
	beq	s6, t0, hwcap
	li	t0, 25
	beq	s6, t0, kind
	li	t0, 31
	beq	s6, t0, kind
	li	t0, 11
	beq	s6, t0, uid
	li	t0, 12
	beq	s6, t0, euid
	li	t0, 13
	beq	s6, t0, gid
	li	t0, 14
	beq	s6, t0, egid
	li	t0, 9
	bgtu	s6, t0, 2f
	li	t0, 3
	bgeu	s6, t0, value
2:	li	t0, 17
	beq	s6, t0, value
	li	t0, 23
	beq	s6, t0, value
	# another kind: printed only with an argument, its value unless it is an address
	beqz	s2, next
	li	t0, 33
	beq	s6, t0, kind
	li	t0, 15
	beq	s6, t0, kind
	li	t0, 24
	beq	s6, t0, kind
	j	value
hwcap:	li	t0, 0x112d
	and	s7, s7, t0
	j	value
uid:	mv	s4, s7
	j	kind
gid:	mv	s5, s7
	j	kind
euid:	xor	s7, s7, s4
	j	value
egid:	xor	s7, s7, s5
	j	value
value:	mv	a0, s6
	call	hex
	li	t0, 32
	sb	t0, 0(s3)
	addi	s3, s3, 1
	mv	a0, s7
	call	hex
	j	nl
kind:	mv	a0, s6
	call	hex
nl:	li	t0, 10
	sb	t0, 0(s3)
	addi	s3, s3, 1
	j	next
done:	li	a0, 0
	call	hex
	li	t0, 10
	sb	t0, 0(s3)
	addi	s3, s3, 1
	li	a0, 1
	la	a1, buf
	sub	a2, s3, a1
	li	a7, 64
	ecall
	li	a0, 0
	li	a7, 93
	ecall
# hex: a0 in hexadecimal, no leading zeros, at s3
hex:	li	t1, 60
	li	t2, 0
3:	srl	t3, a0, t1
	andi	t3, t3, 15
	bnez	t3, 4f
	bnez	t2, 4f
	beqz	t1, 4f
	j	5f
4:	li	t2, 1
	addi	t4, t3, 48
	li	t5, 10
	blt	t3, t5, 6f
	addi	t4, t3, 87
6:	sb	t4, 0(s3)
	addi	s3, s3, 1
5:	addi	t1, t1, -4
	bgez	t1, 3b
	ret
	.bss
	.balign	16
buf:	.zero	4096
