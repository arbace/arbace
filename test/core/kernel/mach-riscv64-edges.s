# CRS23 A5: what no other program here sees (the review's fixtures, one after another; doc/core/SPEC.md §44.7): the first that is wrong ends the
# program with its number.
# exit: 42
	.text
	.globl	_start
_start:	ld	a0, 0(sp)		# argc
	li	a1, 1
	li	s11, 1
	bne	a0, a1, wrong
	ld	a0, 8(sp)		# a name of its own
	lbu	a0, 0(a0)
	li	s11, 2
	beqz	a0, wrong
	la	a0, _start		# the file's header stands before the text, in memory as in the file
	li	a1, -4096
	and	a0, a0, a1
	lbu	a0, 1(a0)
	li	a1, 'E'
	li	s11, 3
	bne	a0, a1, wrong
	call	leaf			# a register set by the caller of a function that ends as another
	li	s1, 1
	call	ends
	li	a1, 9
	li	s11, 4
	bne	s1, a1, wrong
	la	t1, n			# a reservation of 8 bytes, stored to by 4
	lr.d	a0, (t1)
	sc.w	a0, a0, (t1)
	li	s11, 5
	beqz	a0, wrong
	ld	a0, big			# rounded once
	fcvt.s.l fa0, a0
	fmv.x.w	a0, fa0
	andi	a0, a0, 127
	li	a1, 1
	li	s11, 6
	bne	a0, a1, wrong
	li	a0, 1			# the other link register
	li	t0, 0
	jal	t0, milli
	addi	a0, a0, 2
	li	a1, 7
	li	s11, 7
	bne	a0, a1, wrong
	ld	a0, one			# a multiplier without a sign
	li	a1, -1
	mulhsu	a0, a0, a1
	li	s11, 8
	bnez	a0, wrong
	ld	a0, one
	sltiu	a0, a0, -1
	li	s11, 9
	beqz	a0, wrong
	ld	a1, one			# a single without its box, stored as it is
	fmv.d.x	fa0, a1
	la	t1, room
	fsw	fa0, (t1)
	lw	a0, (t1)
	li	a1, 1
	li	s11, 10
	bne	a0, a1, wrong
	ld	a0, ones		# a quotient of 32 bits, its sign extended
	li	a1, 1
	divuw	a0, a0, a1
	li	s11, 11
	bgez	a0, wrong
	li	a0, 5			# a system call's result, not what stood there
	li	a7, 172
	ecall
	li	a1, 5
	li	s11, 12
	beq	a0, a1, wrong
	pause				# hints
	ori	zero, a0, 3
	ori	zero, a0, 1
	ori	zero, a0, 0
	li	a0, 0			# 1,600,000 bytes of stack
	li	a1, 100000
	call	deep
	li	a1, 100000
	li	s11, 13
	bne	a0, a1, wrong
	la	t0, last		# a jump by the other link register to a place that is known
	jr	t0
wrong:	mv	a0, s11
	li	a7, 94
	ecall
ends:	li	s1, 9
	tail	leaf
leaf:	li	t1, 2
	ret
milli:	addi	a0, a0, 4
	jr	t0
deep:	beqz	a1, 1f
	addi	sp, sp, -16
	sd	ra, 8(sp)
	addi	a1, a1, -1
	call	deep
	addi	a0, a0, 1
	ld	ra, 8(sp)
	addi	sp, sp, 16
1:	ret
last:	li	a0, 42
	li	a7, 94
	ecall
	.data
	.p2align 3
n:	.quad 65
big:	.quad 0x4000004000000001
one:	.quad 1
ones:	.quad -1
room:	.quad 0
