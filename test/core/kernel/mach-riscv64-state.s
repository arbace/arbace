# CRS23 A5's judge of single functions (doc/core/SPEC.md §44.7): every function of `functions` is called with every register seeded, and
# all 31 registers as it leaves them and the memory at `area` are written to stdout, 504 bytes a function. The stack and the area are the
# program's own, so that every address is the same wherever it runs. rv64i's output is mach-riscv64-state.txt.
	.text
	.globl	_start
_start:
	la	sp, stack_top
	la	s0, functions
	sd	s0, next, t0
1:	ld	t0, next
	ld	t1, 0(t0)
	beqz	t1, 9f
	addi	t0, t0, 8
	sd	t0, next, t2
	sd	t1, target, t2
	# the area: 32 words of a small sequence
	la	t0, area
	li	t1, 32
	li	t2, 0x9e3779b97f4a7c15
	mv	t3, t2
2:	sd	t3, 0(t0)
	add	t3, t3, t2
	xori	t3, t3, 0x55
	addi	t0, t0, 8
	addi	t1, t1, -1
	bnez	t1, 2b
	# the registers: a0 the area, a1 5, the others seeds
	la	a0, area
	li	a1, 5
	li	a2, -3
	li	a3, 0x123456789abcdef0
	li	a4, 0x80000000
	li	a5, 77
	li	a6, -1
	li	a7, 0x7fffffffffffffff
	li	s0, 0x1000
	li	s1, 0x1001
	li	s2, 0x1002
	li	s3, 0x1003
	li	s4, 0x1004
	li	s5, 0x1005
	li	s6, 0x1006
	li	s7, 0x1007
	li	s8, 0x1008
	li	s9, 0x1009
	li	s10, 0x100a
	li	s11, 0x100b
	li	t0, 0x2000
	li	t2, 0x2002
	li	t3, 0x2003
	li	t4, 0x2004
	li	t5, 0x2005
	li	t6, 0x2006
	li	gp, 0x3000
	li	tp, 0x3001
	addi	sp, sp, -256
	ld	t1, target
	jalr	t1
	.irp	r, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
	sd	x\r, (8 * \r - 8)(sp)
	.endr
	li	a0, 1
	mv	a1, sp
	li	a2, 248
	li	a7, 64
	ecall
	li	a0, 1
	la	a1, area
	li	a2, 256
	li	a7, 64
	ecall
	addi	sp, sp, 256
	j	1b
9:	li	a0, 0
	li	a7, 94
	ecall

# a loop over memory, and its carry
sum128:	li	a2, 0
	li	a3, 0
	beqz	a1, 2f
1:	ld	a4, 0(a0)
	add	a2, a2, a4
	sltu	a4, a2, a4
	add	a3, a3, a4
	addi	a0, a0, 8
	addi	a1, a1, -1
	bnez	a1, 1b
2:	xor	a0, a2, a3
	ret
# registers saved and restored, a function that calls itself
fib:	addi	sp, sp, -32
	sd	ra, 24(sp)
	sd	s0, 16(sp)
	sd	s1, 8(sp)
	mv	s0, a1
	li	t0, 2
	blt	a1, t0, 1f
	addi	a1, a1, -1
	call	fib
	mv	s1, a0
	addi	a1, s0, -2
	call	fib
	add	a0, a0, s1
	j	2f
1:	mv	a0, a1
2:	ld	ra, 24(sp)
	ld	s0, 16(sp)
	ld	s1, 8(sp)
	addi	sp, sp, 32
	ret
# bytes and halves, with and without their signs, put back elsewhere; what a store of a part leaves of a word
parts:	lb	t0, 3(a0)
	lbu	t1, 3(a0)
	lh	t2, 10(a0)
	lhu	t3, 10(a0)
	lw	t4, 20(a0)
	lwu	t5, 20(a0)
	sb	t0, 33(a0)
	sh	t2, 42(a0)
	sw	t4, 52(a0)
	ret
# the 32-bit forms, whose results carry their sign
words:	addw	t0, a4, a4
	addiw	t1, a7, 1
	subw	t2, a3, a5
	sllw	t3, a5, a1
	srlw	t4, a6, a1
	sraw	t5, a4, a1
	srliw	t6, a4, 4
	sraiw	s2, a4, 4
	mulw	s3, a3, a3
	ret
# products' upper halves and quotients, by zero and the one that overflows
muldiv:	mulh	t0, a3, a2
	mulhu	t1, a3, a2
	mulhsu	t2, a2, a3
	div	t3, a3, a2
	rem	t4, a3, a2
	divu	t5, a3, a5
	div	t6, a3, zero
	rem	s2, a3, zero
	li	s3, 1
	slli	s3, s3, 63
	div	s4, s3, a6
	rem	s5, s3, a6
	divw	s6, a4, a6
	remuw	s7, a4, a5
	ret
# atomic operations and a reservation kept, lost to another address, and none
atoms:	amoadd.d	t0, a5, (a0)
	addi	t6, a0, 8
	amomaxu.w	t1, a4, (t6)
	amomin.w.aqrl	t2, a4, (t6)
	addi	t6, a0, 16
	amoswap.d	t3, a3, (t6)
1:	lr.d	t4, (a0)
	addi	t4, t4, 1
	sc.d	t5, t4, (a0)
	bnez	t5, 1b
	lr.w	s2, (a0)
	sc.w	s3, a2, (t6)
	sc.w	s4, a2, (a0)
	ret
# a register both read and written, and calls and a jump through registers
	.globl	twice, away, midway
twice:	addi	sp, sp, -16
	sd	ra, 8(sp)
	la	t0, helper
	jalr	t0
	la	ra, helper
	jalr	ra, 0(ra)
	ld	ra, 8(sp)
	addi	sp, sp, 16
	la	t1, away
	jr	t1
helper:	add	a1, a1, a1
	sub	a2, a5, a2
	ret
away:	xor	a1, a1, a2
	ret
# jumps that leave an address behind in another register than x1 and x5: the register is written
link:	jal	t3, 1f
	li	a5, 0
1:	la	t2, 2f
	jalr	t1, 0(t2)
	li	a4, 0
2:	mv	s2, ra
	li	t0, 9
	call	mid
	add	a6, a6, t0
	li	t0, 40
	li	s4, 50
	call	midway
	# a call through ra itself, to a place only the memory says: it leaves s2 alone, and others that it might be do not
	la	s3, later
	ld	ra, 8(s3)
	jalr	ra, 0(ra)
	# a jump back into a block, to a place no name says
	sltu	s6, a0, zero
	li	s5, 3
5:	add	a7, a7, s5
	bnez	s6, 6f
	li	s6, 1
	li	s5, 10
	la	t2, 5b
	jr	t2
6:	mv	ra, s2
	# a jump to a place only the memory says
	la	s3, later
	ld	s3, 0(s3)
	jr	s3
# entered at its middle too, where its first instructions' numbers hold no more
mid:	li	t0, 4
	li	s4, 5
midway:	add	a1, a1, t0
	mul	a2, a2, s4
	ret

	.data
	.p2align 3
functions:
	.quad	sum128, fib, parts, words, muldiv, atoms, twice, link, 0
later:	.quad	away, helper
	.bss
	.p2align 4
next:	.zero	8
target:	.zero	8
area:	.zero	256
	.zero	8192
stack_top:
	.zero	16
