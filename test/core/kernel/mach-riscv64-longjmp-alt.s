# mach-longjmp.c's PART 5 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): a stack of the handlers' own (sigaltstack), left by a jump and begun at its top again
# exit: 0
                                        # Start of file scope inline assembly
	.text
	.globl	_start
_start:
	call	main
	li	a7, 94
	ecall
	unimp
	.type	setjmp,@function
setjmp:
	sd	s0, 0(a0)
	sd	s1, 8(a0)
	sd	s2, 16(a0)
	sd	s3, 24(a0)
	sd	s4, 32(a0)
	sd	s5, 40(a0)
	sd	s6, 48(a0)
	sd	s7, 56(a0)
	sd	s8, 64(a0)
	sd	s9, 72(a0)
	sd	s10, 80(a0)
	sd	s11, 88(a0)
	sd	sp, 96(a0)
	sd	ra, 104(a0)
	fsd	fs0, 112(a0)
	fsd	fs1, 120(a0)
	fsd	fs2, 128(a0)
	fsd	fs3, 136(a0)
	fsd	fs4, 144(a0)
	fsd	fs5, 152(a0)
	fsd	fs6, 160(a0)
	fsd	fs7, 168(a0)
	fsd	fs8, 176(a0)
	fsd	fs9, 184(a0)
	fsd	fs10, 192(a0)
	fsd	fs11, 200(a0)
	li	a0, 0
	ret
	.type	longjmp,@function
longjmp:
	ld	s0, 0(a0)
	ld	s1, 8(a0)
	ld	s2, 16(a0)
	ld	s3, 24(a0)
	ld	s4, 32(a0)
	ld	s5, 40(a0)
	ld	s6, 48(a0)
	ld	s7, 56(a0)
	ld	s8, 64(a0)
	ld	s9, 72(a0)
	ld	s10, 80(a0)
	ld	s11, 88(a0)
	ld	sp, 96(a0)
	ld	ra, 104(a0)
	fld	fs0, 112(a0)
	fld	fs1, 120(a0)
	fld	fs2, 128(a0)
	fld	fs3, 136(a0)
	fld	fs4, 144(a0)
	fld	fs5, 152(a0)
	fld	fs6, 160(a0)
	fld	fs7, 168(a0)
	fld	fs8, 176(a0)
	fld	fs9, 184(a0)
	fld	fs10, 192(a0)
	fld	fs11, 200(a0)
	seqz	a0, a1
	add	a0, a0, a1
	ret
	.type	sigsetjmp,@function
sigsetjmp:
	bnez	a1, .Ltmp0
	tail	setjmp
.Ltmp0:
	sd	ra, 208(a0)
	sd	s0, 224(a0)
	mv	s0, a0
	call	setjmp
	mv	a1, a0
	mv	a0, s0
	ld	s0, 224(a0)
	ld	ra, 208(a0)
	tail	sigsetjmp_tail
                                        # End of file scope inline assembly
	.globl	sigsetjmp_tail                  # -- Begin function sigsetjmp_tail
	.p2align	1
	.type	sigsetjmp_tail,@function
sigsetjmp_tail:                         # @sigsetjmp_tail
# %bb.0:
	mv	a4, a1
	seqz	a1, a1
	addi	a0, a0, 272
	addi	a2, a1, -1
	neg	a3, a1
	and	a1, a2, a0
	and	a2, a3, a0
	li	a7, 135
	li	a3, 8
	li	a0, 2
	#APP
	ecall
	#NO_APP
	mv	a0, a4
	ret
.Lfunc_end0:
	.size	sigsetjmp_tail, .Lfunc_end0-sigsetjmp_tail
                                        # -- End function
	.globl	main                            # -- Begin function main
	.p2align	1
	.type	main,@function
main:                                   # @main
# %bb.0:
	addi	sp, sp, -128
	sd	ra, 120(sp)                     # 8-byte Folded Spill
	sd	s0, 112(sp)                     # 8-byte Folded Spill
	sd	s1, 104(sp)                     # 8-byte Folded Spill
	lui	a0, %hi(.L__const.main.a)
	addi	a0, a0, %lo(.L__const.main.a)
	ld	a1, 0(a0)
	ld	a2, 8(a0)
	ld	a0, 16(a0)
	lui	a3, %hi(.L__const.main.b)
	addi	a3, a3, %lo(.L__const.main.b)
	lui	a4, %hi(.L__const.main.s)
	addi	a4, a4, %lo(.L__const.main.s)
	ld	a5, 0(a3)
	ld	a6, 8(a3)
	ld	a3, 16(a3)
	ld	a7, 0(a4)
	ld	t0, 8(a4)
	ld	a4, 16(a4)
	sd	a1, 80(sp)
	sd	a2, 88(sp)
	sd	a0, 96(sp)
	sd	a5, 56(sp)
	sd	a6, 64(sp)
	sd	a3, 72(sp)
	sd	a7, 32(sp)
	sd	t0, 40(sp)
	sd	a4, 48(sp)
	li	a7, 132
	addi	a1, sp, 8
	li	a2, 0
	li	a3, 0
	li	a0, 0
	#APP
	ecall
	#NO_APP
	mv	a1, a0
	li	a0, 1
	bnez	a1, .LBB1_10
# %bb.1:
	lw	a1, 16(sp)
	li	a2, 2
	bne	a1, a2, .LBB1_10
# %bb.2:
	ld	a1, 8(sp)
	bnez	a1, .LBB1_10
# %bb.3:
	ld	a1, 24(sp)
	bnez	a1, .LBB1_10
# %bb.4:
	li	a2, 0
	li	a3, 0
	li	a0, 100
	sd	a0, 48(sp)
	addi	a0, sp, 32
	li	a7, 132
	#APP
	ecall
	#NO_APP
	li	a1, -12
	bne	a0, a1, .LBB1_8
# %bb.5:
	li	a1, 0
	li	a2, 0
	li	a3, 0
	li	a0, 4
	lui	a4, 16
	sw	a0, 40(sp)
	sd	a4, 48(sp)
	addi	a0, sp, 32
	li	a7, 132
	#APP
	ecall
	#NO_APP
	li	a1, -22
	bne	a0, a1, .LBB1_9
# %bb.6:
	sw	zero, 40(sp)
	li	a7, 132
	addi	a0, sp, 32
	li	a1, 0
	li	a2, 0
	li	a3, 0
	#APP
	ecall
	#NO_APP
	beqz	a0, .LBB1_11
.LBB1_7:
	li	a0, 4
	j	.LBB1_10
.LBB1_8:
	li	a0, 2
	j	.LBB1_10
.LBB1_9:
	li	a0, 3
.LBB1_10:
	ld	ra, 120(sp)                     # 8-byte Folded Reload
	ld	s0, 112(sp)                     # 8-byte Folded Reload
	ld	s1, 104(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 128
	ret
.LBB1_11:
	li	a7, 132
	addi	a1, sp, 8
	li	a2, 0
	li	a3, 0
	#APP
	ecall
	#NO_APP
	bnez	a0, .LBB1_7
# %bb.12:
	ld	a1, 8(sp)
	lui	s0, %hi(alt)
	addi	s0, s0, %lo(alt)
	li	a0, 4
	bne	a1, s0, .LBB1_10
# %bb.13:
	lw	a1, 16(sp)
	bnez	a1, .LBB1_10
# %bb.14:
	ld	a1, 24(sp)
	lui	a2, 16
	bne	a1, a2, .LBB1_10
# %bb.15:
	li	a7, 134
	addi	a1, sp, 80
	li	a3, 8
	li	a0, 10
	li	a2, 0
	#APP
	ecall
	#NO_APP
	mv	a1, a0
	li	a0, 5
	bnez	a1, .LBB1_10
# %bb.16:
	li	a7, 134
	addi	a1, sp, 56
	li	a3, 8
	li	a0, 12
	li	a2, 0
	#APP
	ecall
	#NO_APP
	mv	a1, a0
	li	a0, 5
	bnez	a1, .LBB1_10
# %bb.17:
	li	a0, 10
	call	self
	lui	s1, %hi(.L_MergedGlobals)
	addi	s1, s1, %lo(.L_MergedGlobals)
	ld	a1, 8(s1)
	ld	a2, 8(s1)
	li	a0, 6
	bltu	a2, s0, .LBB1_10
# %bb.18:
	ld	a2, 8(s1)
	lui	a3, 16
	add	a3, a3, s0
	bgeu	a2, a3, .LBB1_10
# %bb.19:
	lw	a2, 56(s1)
	li	a3, 1
	bne	a2, a3, .LBB1_10
# %bb.20:
	ld	a2, 48(s1)
	bne	a2, s0, .LBB1_10
# %bb.21:
	ld	a2, 16(s1)
	li	a3, -1
	bne	a2, a3, .LBB1_10
# %bb.22:
	lw	a2, 0(s1)
	li	a0, 7
	bnez	a2, .LBB1_10
# %bb.23:
	ld	a2, 24(s1)
	bne	a2, s0, .LBB1_10
# %bb.24:
	ld	a2, 32(s1)
	lui	a3, 16
	bne	a2, a3, .LBB1_10
# %bb.25:
	sd	a1, 0(sp)                       # 8-byte Folded Spill
	li	a0, 1
	sd	a0, 40(s1)
	call	leave
	mv	a1, a0
	li	a2, 10
	li	a0, 8
	bne	a1, a2, .LBB1_10
# %bb.26:
	ld	a2, 8(s1)
	ld	a1, 0(sp)                       # 8-byte Folded Reload
	bne	a2, a1, .LBB1_10
# %bb.27:
	li	a7, 132
	addi	a1, sp, 8
	li	a2, 0
	li	a3, 0
	li	a0, 0
	#APP
	ecall
	#NO_APP
	bnez	a0, .LBB1_33
# %bb.28:
	lw	a1, 16(sp)
	li	a0, 9
	bnez	a1, .LBB1_10
# %bb.29:
	call	leave
	li	a1, 10
	bne	a0, a1, .LBB1_34
# %bb.30:
	ld	a2, 8(s1)
	li	a0, 10
	ld	a1, 0(sp)                       # 8-byte Folded Reload
	bne	a2, a1, .LBB1_10
# %bb.31:
	sd	zero, 40(s1)
	li	a0, 12
	call	self
	ld	a0, 8(s1)
	bgeu	a0, s0, .LBB1_35
# %bb.32:
	li	a0, 1
	j	.LBB1_36
.LBB1_33:
	li	a0, 9
	j	.LBB1_10
.LBB1_34:
	li	a0, 10
	j	.LBB1_10
.LBB1_35:
	ld	a0, 8(s1)
	lui	a1, 16
	add	a1, a1, s0
	sltu	a0, a0, a1
	xori	a0, a0, 1
.LBB1_36:
	beqz	a0, .LBB1_41
# %bb.37:
	lw	a0, 56(s1)
	bnez	a0, .LBB1_41
# %bb.38:
	ld	a1, 16(s1)
	li	a0, 11
	bnez	a1, .LBB1_10
# %bb.39:
	li	a1, 2
	li	a7, 132
	addi	a0, sp, 32
	sw	a1, 40(sp)
	li	a1, 0
	li	a2, 0
	li	a3, 0
	#APP
	ecall
	#NO_APP
	beqz	a0, .LBB1_42
.LBB1_40:
	li	a0, 12
	j	.LBB1_10
.LBB1_41:
	li	a0, 11
	j	.LBB1_10
.LBB1_42:
	li	a7, 132
	addi	a1, sp, 8
	li	a2, 0
	li	a3, 0
	#APP
	ecall
	#NO_APP
	bnez	a0, .LBB1_40
# %bb.43:
	lw	a1, 16(sp)
	li	a2, 2
	li	a0, 12
	bne	a1, a2, .LBB1_10
# %bb.44:
	li	a0, 10
	call	self
	ld	a0, 8(s1)
	bgeu	a0, s0, .LBB1_46
# %bb.45:
	li	a0, 1
	j	.LBB1_47
.LBB1_46:
	ld	a0, 8(s1)
	lui	a1, 16
	add	a1, a1, s0
	sltu	a0, a0, a1
	xori	a0, a0, 1
.LBB1_47:
	lw	a1, 56(s1)
	addi	a1, a1, -2
	seqz	a1, a1
	and	a0, a0, a1
	addi	a0, a0, -1
	andi	a0, a0, 13
	j	.LBB1_10
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.p2align	1                               # -- Begin function handler
	.type	handler,@function
handler:                                # @handler
# %bb.0:
	addi	sp, sp, -16
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	sd	s0, 0(sp)                       # 8-byte Folded Spill
	addi	s0, sp, 16
	mv	a5, a2
	mv	a4, a0
	li	a0, 0
	li	a2, 0
	li	a3, 0
	lui	t0, %hi(.L_MergedGlobals)
	addi	t0, t0, %lo(.L_MergedGlobals)
	sd	s0, 8(t0)
	addi	a6, t0, 48
	li	a7, 132
	mv	a1, a6
	#APP
	ecall
	#NO_APP
	li	a7, 132
	li	a1, 0
	li	a2, 0
	li	a3, 0
	mv	a0, a6
	#APP
	ecall
	#NO_APP
	sd	a0, 16(t0)
	ld	a0, 24(a5)
	ld	a1, 16(a5)
	ld	a2, 32(a5)
	sw	a0, 0(t0)
	sd	a1, 24(t0)
	sd	a2, 32(t0)
	ld	a0, 40(t0)
	bnez	a0, .LBB2_2
# %bb.1:
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	ld	s0, 0(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 16
	ret
.LBB2_2:
	addi	a0, t0, 72
	mv	a1, a4
	call	longjmp
.Lfunc_end2:
	.size	handler, .Lfunc_end2-handler
                                        # -- End function
	.p2align	1                               # -- Begin function self
	.type	self,@function
self:                                   # @self
# %bb.0:
	mv	a4, a0
	li	a7, 172
	li	a1, 0
	li	a2, 0
	li	a3, 0
	li	a0, 0
	#APP
	ecall
	#NO_APP
	li	a7, 129
	mv	a1, a4
	li	a2, 0
	li	a3, 0
	#APP
	ecall
	#NO_APP
	ret
.Lfunc_end3:
	.size	self, .Lfunc_end3-self
                                        # -- End function
	.p2align	1                               # -- Begin function leave
	.type	leave,@function
leave:                                  # @leave
# %bb.0:
	addi	sp, sp, -16
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	lui	a0, %hi(.L_MergedGlobals+72)
	addi	a0, a0, %lo(.L_MergedGlobals+72)
	li	a1, 1
	call	sigsetjmp
	mv	a1, a0
	bnez	a0, .LBB4_2
# %bb.1:
	li	a0, 10
	call	self
	li	a1, -1
.LBB4_2:
	mv	a0, a1
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 16
	ret
.Lfunc_end4:
	.size	leave, .Lfunc_end4-leave
                                        # -- End function
	.type	.L__const.main.a,@object        # @__const.main.a
	.section	.rodata,"a",@progbits
	.p2align	3, 0x0
.L__const.main.a:
	.quad	handler
	.quad	134217732                       # 0x8000004
	.quad	0                               # 0x0
	.size	.L__const.main.a, 24

	.type	.L__const.main.b,@object        # @__const.main.b
	.p2align	3, 0x0
.L__const.main.b:
	.quad	handler
	.quad	4                               # 0x4
	.quad	0                               # 0x0
	.size	.L__const.main.b, 24

	.type	alt,@object                     # @alt
	.local	alt
	.comm	alt,65536,16
	.type	.L__const.main.s,@object        # @__const.main.s
	.p2align	3, 0x0
.L__const.main.s:
	.quad	alt
	.word	0                               # 0x0
	.zero	4
	.quad	65536                           # 0x10000
	.size	.L__const.main.s, 24

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.local	.L_MergedGlobals
	.comm	.L_MergedGlobals,472,8
held.1 = .L_MergedGlobals
	.size	held.1, 4
where = .L_MergedGlobals+8
	.size	where, 8
set = .L_MergedGlobals+16
	.size	set, 8
held.0 = .L_MergedGlobals+24
	.size	held.0, 8
held.2 = .L_MergedGlobals+32
	.size	held.2, 8
jumps = .L_MergedGlobals+40
	.size	jumps, 8
seen = .L_MergedGlobals+48
	.size	seen, 24
A = .L_MergedGlobals+72
	.size	A, 400
