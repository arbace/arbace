# rv64i's program (RV7): C, every compressed instruction written as itself (the decoder's expansions through the CompressPats),
# self-checking
# exit: 0
# stdout: "ok\n"
# with: lib/check.s
# CHECK REG, VALUE, N: check N fails (lib/check.s's fail: "FAIL N", exit N) unless REG holds VALUE; t5 used
	.macro	CHECK reg, val, n
	li	t5, \val
	beq	\reg, t5, 1f
	li	a0, \n
	j	fail
1:
	.endm
	.text
	.globl	_start
_start:
	c.li	a0, 5
	CHECK	a0, 5, 1
	c.addi	a0, -3
	CHECK	a0, 2, 2
	c.lui	a1, 1
	CHECK	a1, 0x1000, 3
	c.lui	a1, 0xfffff
	CHECK	a1, -4096, 4
	li	a0, 0x7fffffff
	c.addiw	a0, 1
	CHECK	a0, -2147483648, 5
	c.li	a0, 9
	c.mv	a2, a0
	c.add	a2, a0
	CHECK	a2, 18, 6
	c.li	a1, 4
	c.sub	a0, a1
	CHECK	a0, 5, 7
	c.li	a0, 12
	c.li	a1, 10
	c.xor	a0, a1
	CHECK	a0, 6, 8
	c.or	a0, a1
	CHECK	a0, 14, 9
	c.and	a0, a1
	CHECK	a0, 10, 10
	li	a0, 0x7fffffff
	c.li	a1, -1
	c.subw	a0, a1
	CHECK	a0, -2147483648, 11
	c.addw	a0, a1
	CHECK	a0, 0x7fffffff, 12
	c.li	a0, -16
	c.srli	a0, 60
	CHECK	a0, 15, 13
	c.li	a0, -16
	c.srai	a0, 2
	CHECK	a0, -4, 14
	c.andi	a0, 13
	CHECK	a0, 12, 15
	c.slli	a0, 58
	CHECK	a0, 0x3000000000000000, 16
	mv	s1, sp
	c.addi16sp	sp, -64
	sub	a0, s1, sp
	CHECK	a0, 64, 17
	c.addi4spn	a0, sp, 16
	sub	a0, a0, sp
	CHECK	a0, 16, 18
	li	a1, 0x1122334455667788
	c.sdsp	a1, 8(sp)
	c.ldsp	a2, 8(sp)
	CHECK	a2, 0x1122334455667788, 19
	c.lwsp	a2, 12(sp)
	CHECK	a2, 0x11223344, 20
	li	a1, -2
	c.swsp	a1, 16(sp)
	c.lwsp	a2, 16(sp)
	CHECK	a2, -2, 21
	mv	s0, sp
	c.sd	a1, 24(s0)
	c.ld	a3, 24(s0)
	CHECK	a3, -2, 22
	c.li	a1, 7
	c.sw	a1, 28(s0)
	c.lw	a3, 28(s0)
	CHECK	a3, 7, 23
	li	a1, 0x400921fb54442d18
	fmv.d.x	fa0, a1
	c.fsdsp	fa0, 32(sp)
	c.fldsp	fa1, 32(sp)
	fmv.x.d	a2, fa1
	CHECK	a2, 0x400921fb54442d18, 24
	c.fsd	fa1, 40(s0)
	c.fld	fa2, 40(s0)
	fmv.x.d	a2, fa2
	CHECK	a2, 0x400921fb54442d18, 25
	c.addi16sp	sp, 64
	sub	a0, s1, sp
	CHECK	a0, 0, 26
	c.nop
	c.li	a0, 0
	c.beqz	a0, 2f
	c.li	a0, 27
	c.j	fail2
2:	c.bnez	a0, fail2
	c.li	a0, 1
	c.bnez	a0, 3f
	c.li	a0, 28
	c.j	fail2
3:	lla	a5, 4f
	c.jr	a5
	c.li	a0, 29
	c.j	fail2
4:	lla	a5, sub5
	c.jalr	a5
back5:	lla	a0, back5
	sub	a0, ra, a0
	CHECK	a0, 0, 30
	CHECK	a4, 25, 31
	c.j	pass2
sub5:	c.li	a4, 25
	c.jr	ra
fail2:	j	fail
pass2:	j	pass
