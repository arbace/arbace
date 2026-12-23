# CRS23 A5: a multiplication and an addition rounded once, held to rv64i's: every three of 26 operands of each format, and 4,000 by chance, two or three
# forms each; a line for each part, its results mixed into one number (doc/core/SPEC.md §44.6);
# then one sum that is a tie but for what a shift takes away
# exit: 0
# stdout: "37cbebc506203e9d\nbdd57d5a904dd1e9\n45d51732aefde1f0\n1ad3a5621d26a74b\ne94805a091d94bd5\n"
	.text
	.globl	_start
_start:	li	s0, 0
	li	s1, 88172645463325252
	la	s2, doubles		# every three of the table's
	li	s3, 0
1:	li	s4, 0
2:	li	s5, 0
3:	slli	t0, s3, 3
	add	t0, t0, s2
	fld	fa0, 0(t0)
	slli	t0, s4, 3
	add	t0, t0, s2
	fld	fa1, 0(t0)
	slli	t0, s5, 3
	add	t0, t0, s2
	fld	fa2, 0(t0)
	fmadd.d fa3, fa0, fa1, fa2
	fmv.x.d	a0, fa3
	call	mix
	fnmsub.d fa3, fa0, fa1, fa2
	fmv.x.d	a0, fa3
	call	mix
	addi	s5, s5, 1
	li	t0, 26
	bne	s5, t0, 3b
	addi	s4, s4, 1
	bne	s4, t0, 2b
	addi	s3, s3, 1
	bne	s3, t0, 1b
	call	hex
	la	s2, singles		# every three of the table's
	li	s3, 0
1:	li	s4, 0
2:	li	s5, 0
3:	slli	t0, s3, 2
	add	t0, t0, s2
	flw	fa0, 0(t0)
	slli	t0, s4, 2
	add	t0, t0, s2
	flw	fa1, 0(t0)
	slli	t0, s5, 2
	add	t0, t0, s2
	flw	fa2, 0(t0)
	fmadd.s fa3, fa0, fa1, fa2
	fmv.x.w	a0, fa3
	call	mix
	fnmsub.s fa3, fa0, fa1, fa2
	fmv.x.w	a0, fa3
	call	mix
	addi	s5, s5, 1
	li	t0, 26
	bne	s5, t0, 3b
	addi	s4, s4, 1
	bne	s4, t0, 2b
	addi	s3, s3, 1
	bne	s3, t0, 1b
	call	hex
	li	s2, 0			# numbers by chance: c near the product, the product near the least number, and c the rounded product taken away
1:	call	rand
	li	t2, 959
	call	neard
	fmv.d.x	fa0, a0
	call	rand
	li	t2, 959
	andi	t3, s2, 1
	beqz	t3, 2f
	li	t2, 1
2:	call	neard
	fmv.d.x	fa1, a0
	call	rand
	andi	t3, s2, 1
	li	t2, 959
	beqz	t3, 2f
	li	t2, 1
2:	call	neard
	fmv.d.x	fa2, a0
	fmadd.d fa3, fa0, fa1, fa2
	fmv.x.d	a0, fa3
	call	mix
	fmul.d fa2, fa0, fa1
	fmsub.d fa3, fa0, fa1, fa2
	fmv.x.d	a0, fa3
	call	mix
	fnmadd.d fa3, fa0, fa1, fa2
	fmv.x.d	a0, fa3
	call	mix
	addi	s2, s2, 1
	li	t0, 4000
	bne	s2, t0, 1b
	call	hex
	li	s2, 0			# numbers by chance: c near the product, the product near the least number, and c the rounded product taken away
1:	call	rand
	li	t2, 111
	call	nears
	fmv.w.x	fa0, a0
	call	rand
	li	t2, 111
	andi	t3, s2, 1
	beqz	t3, 2f
	li	t2, 1
2:	call	nears
	fmv.w.x	fa1, a0
	call	rand
	andi	t3, s2, 1
	li	t2, 111
	beqz	t3, 2f
	li	t2, 1
2:	call	nears
	fmv.w.x	fa2, a0
	fmadd.s fa3, fa0, fa1, fa2
	fmv.x.w	a0, fa3
	call	mix
	fmul.s fa2, fa0, fa1
	fmsub.s fa3, fa0, fa1, fa2
	fmv.x.w	a0, fa3
	call	mix
	fnmadd.s fa3, fa0, fa1, fa2
	fmv.x.w	a0, fa3
	call	mix
	addi	s2, s2, 1
	li	t0, 4000
	bne	s2, t0, 1b
	call	hex
	la	t0, last
	fld	fa0, 0(t0)
	fld	fa1, 8(t0)
	fld	fa2, 16(t0)
	fmadd.d	fa3, fa0, fa1, fa2
	fmv.x.d	s0, fa3
	call	hex
	li	a0, 0
	li	a7, 94
	ecall
mix:	xor	s0, s0, a0
	li	t6, 0x9e3779b97f4a7c15
	mul	s0, s0, t6
	srli	t6, s0, 29
	xor	s0, s0, t6
	ret
rand:	slli	t6, s1, 13		# xorshift
	xor	s1, s1, t6
	srli	t6, s1, 7
	xor	s1, s1, t6
	slli	t6, s1, 17
	xor	s1, s1, t6
	mv	a0, s1
	ret
neard:	srli	t0, a0, 52		# a0's exponent made t2 and 0 to 127
	andi	t0, t0, 127
	add	t0, t0, t2
	slli	t0, t0, 52
	li	t1, 0x800fffffffffffff
	and	a0, a0, t1
	or	a0, a0, t0
	ret
nears:	srli	t0, a0, 40		# a0's exponent made t2 and 0 to 31
	andi	t0, t0, 31
	add	t0, t0, t2
	slli	t0, t0, 23
	li	t1, 0x807fffff
	and	a0, a0, t1
	or	a0, a0, t0
	ret
hex:	la	a1, line+16		# s0 in hexadecimal, a line
	li	t0, 16
	mv	t1, s0
1:	andi	t2, t1, 15
	la	t3, digits
	add	t3, t3, t2
	lbu	t2, 0(t3)
	addi	a1, a1, -1
	sb	t2, 0(a1)
	srli	t1, t1, 4
	addi	t0, t0, -1
	bnez	t0, 1b
	li	a0, 1
	li	a2, 17
	li	a7, 64
	ecall
	li	s0, 0
	ret
	.section .rodata
digits:	.ascii	"0123456789abcdef"
	.p2align 3
doubles:	.quad 0, 0x8000000000000000, 1, 0x8000000000000001, 0x000fffffffffffff, 0x0010000000000000, 0x0010000000000001, 0x3ff0000000000000, 0xbff0000000000000, 0x3ff0000000000001, 0x3fefffffffffffff, 0x3ca0000000000000, 0xbca0000000000001, 0x4340000000000000, 0x7fefffffffffffff, 0xffefffffffffffff, 0x7fe0000000000000, 0x7ff0000000000000, 0xfff0000000000000, 0x7ff8000000000000, 0x7ff0000000000001, 0x1ff0000000000000, 0x5fe8000000000001, 0x2000000000000001, 0x41a0000002000000, 0x4190000004000000
last:	.quad 0x54ca9e8d48000000, 0xd46ce0ac02000000, 0xe150000000000001
singles:	.word 0, 0x80000000, 1, 0x80000001, 0x007fffff, 0x00800000, 0x00800001, 0x3f800000, 0xbf800000, 0x3f800001, 0x3f7fffff, 0x33800000, 0xb3800001, 0x4b800000, 0x7f7fffff, 0xff7fffff, 0x7f000000, 0x7f800000, 0xff800000, 0x7fc00000, 0x7f800001, 0x1f800000, 0x5f400001, 0x20000001, 0x45800800, 0x45801800
	.data
line:	.ascii	"................\n"
