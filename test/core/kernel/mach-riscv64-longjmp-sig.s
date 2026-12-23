# mach-longjmp.c's PART 3 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): siglongjmp out of a handler, the mask saved and not, and of two signals of one call's end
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
	addi	sp, sp, -96
	sd	ra, 88(sp)                      # 8-byte Folded Spill
	sd	s0, 80(sp)                      # 8-byte Folded Spill
	sd	s1, 72(sp)                      # 8-byte Folded Spill
	li	a2, 0
	lui	a0, %hi(.L__const.main.a)
	addi	a0, a0, %lo(.L__const.main.a)
	ld	a1, 0(a0)
	ld	a3, 8(a0)
	lui	a4, %hi(.L__const.main.b)
	addi	a4, a4, %lo(.L__const.main.b)
	ld	a0, 16(a0)
	ld	a5, 0(a4)
	ld	a6, 8(a4)
	ld	a4, 16(a4)
	sd	a1, 40(sp)
	sd	a3, 48(sp)
	sd	a0, 56(sp)
	li	a0, 5
	sd	a5, 16(sp)
	sd	a6, 24(sp)
	sd	a4, 32(sp)
	slli	a0, a0, 9
	sd	a0, 8(sp)
	sd	zero, 0(sp)
	addi	a1, sp, 40
	li	a7, 134
	li	a3, 8
	li	a0, 10
	#APP
	ecall
	#NO_APP
	li	a4, 1
	beqz	a0, .LBB1_2
.LBB1_1:
	mv	a1, a4
	j	.LBB1_7
.LBB1_2:
	li	a2, 0
	addi	a1, sp, 16
	li	a7, 134
	li	a3, 8
	li	a0, 12
	#APP
	ecall
	#NO_APP
	mv	a1, a4
	bnez	a0, .LBB1_7
# %bb.3:
	li	s0, 1
	li	a1, 5
	mv	a0, s0
	call	out
	li	a2, 10
	li	a1, 2
	bne	a0, a2, .LBB1_7
# %bb.4:
	lui	a0, %hi(.L_MergedGlobals)
	lw	a0, %lo(.L_MergedGlobals)(a0)
	bne	a0, s0, .LBB1_7
# %bb.5:
	li	a0, 0
	addi	a2, sp, 64
	li	a7, 135
	sd	zero, 64(sp)
	li	a3, 8
	li	a1, 0
	#APP
	ecall
	#NO_APP
	ld	a0, 64(sp)
	beqz	a0, .LBB1_8
# %bb.6:
	li	a1, 3
.LBB1_7:
	mv	a0, a1
	ld	ra, 88(sp)                      # 8-byte Folded Reload
	ld	s0, 80(sp)                      # 8-byte Folded Reload
	ld	s1, 72(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 96
	ret
.LBB1_8:
	li	a0, 1
	li	a1, 6
	call	out
	li	a1, 10
	li	a4, 4
	bne	a0, a1, .LBB1_1
# %bb.9:
	lui	a0, %hi(.L_MergedGlobals)
	lw	a0, %lo(.L_MergedGlobals)(a0)
	li	a1, 2
	bne	a0, a1, .LBB1_1
# %bb.10:
	li	a0, 0
	addi	a2, sp, 64
	li	a7, 135
	sd	zero, 64(sp)
	li	a3, 8
	li	a1, 0
	#APP
	ecall
	#NO_APP
	ld	a0, 64(sp)
	mv	a1, a4
	bnez	a0, .LBB1_7
# %bb.11:
	li	a1, 7
	call	out
	li	a2, 10
	li	a1, 5
	bne	a0, a2, .LBB1_7
# %bb.12:
	lui	a0, %hi(.L_MergedGlobals)
	lw	a0, %lo(.L_MergedGlobals)(a0)
	li	a2, 3
	bne	a0, a2, .LBB1_7
# %bb.13:
	li	a0, 0
	addi	a2, sp, 64
	li	a7, 135
	sd	zero, 64(sp)
	li	a3, 8
	li	a1, 0
	#APP
	ecall
	#NO_APP
	ld	a0, 64(sp)
	li	a1, 512
	bne	a0, a1, .LBB1_19
# %bb.14:
	li	a2, 0
	mv	a1, sp
	li	a7, 135
	li	a3, 8
	li	a0, 2
	#APP
	ecall
	#NO_APP
	li	a4, 7
	bnez	a0, .LBB1_1
# %bb.15:
	addi	a2, sp, 64
	li	s0, 8
	sd	zero, 64(sp)
	li	a7, 135
	li	a1, 0
	mv	a3, s0
	#APP
	ecall
	#NO_APP
	ld	a0, 64(sp)
	mv	a1, a4
	bnez	a0, .LBB1_7
# %bb.16:
	li	a0, 12
	call	self
	lui	a0, %hi(.L_MergedGlobals)
	lw	a0, %lo(.L_MergedGlobals+4)(a0)
	li	a2, 1
	mv	a1, s0
	bne	a0, a2, .LBB1_7
# %bb.17:
	li	a2, 0
	addi	a1, sp, 8
	li	a7, 135
	li	a3, 8
	li	a0, 2
	#APP
	ecall
	#NO_APP
	beqz	a0, .LBB1_20
# %bb.18:
	li	a1, 9
	j	.LBB1_7
.LBB1_19:
	li	a1, 6
	j	.LBB1_7
.LBB1_20:
	li	s1, 10
	mv	a0, s1
	call	self
	li	a0, 12
	call	self
	lui	s0, %hi(.L_MergedGlobals+8)
	addi	s0, s0, %lo(.L_MergedGlobals+8)
	li	a1, 1
	mv	a0, s0
	call	sigsetjmp
	li	a4, 11
	beq	a0, s1, .LBB1_23
# %bb.21:
	mv	a1, a4
	bnez	a0, .LBB1_7
# %bb.22:
	li	a2, 0
	mv	a1, sp
	li	a7, 135
	li	a3, 8
	li	a0, 2
	#APP
	ecall
	#NO_APP
	li	a1, 10
	j	.LBB1_7
.LBB1_23:
	lui	a0, %hi(.L_MergedGlobals)
	lw	a1, %lo(.L_MergedGlobals)(a0)
	li	a2, 4
	bne	a1, a2, .LBB1_1
# %bb.24:
	lw	a0, %lo(.L_MergedGlobals+4)(a0)
	li	a1, 2
	bne	a0, a1, .LBB1_1
# %bb.25:
	li	a0, 0
	addi	a2, sp, 64
	li	a7, 135
	sd	zero, 64(sp)
	li	a3, 8
	li	a1, 0
	#APP
	ecall
	#NO_APP
	ld	a0, 64(sp)
	ld	a2, 8(sp)
	mv	a1, a4
	bne	a0, a2, .LBB1_7
# %bb.26:
	li	a2, 0
	lui	a0, %hi(on_usr2)
	addi	a0, a0, %lo(on_usr2)
	lui	a1, %hi(on_usr1)
	addi	a1, a1, %lo(on_usr1)
	sd	a0, 40(sp)
	sd	a1, 16(sp)
	addi	a1, sp, 40
	li	a7, 134
	li	a3, 8
	li	a0, 10
	#APP
	ecall
	#NO_APP
	beqz	a0, .LBB1_28
# %bb.27:
	li	a1, 12
	j	.LBB1_7
.LBB1_28:
	li	a2, 0
	addi	a1, sp, 16
	li	a4, 12
	li	a7, 134
	li	a3, 8
	mv	a0, a4
	#APP
	ecall
	#NO_APP
	mv	a1, a4
	bnez	a0, .LBB1_7
# %bb.29:
	li	a0, 10
	call	self
	li	s1, 12
	mv	a0, s1
	call	self
	li	a1, 1
	mv	a0, s0
	call	sigsetjmp
	li	a4, 14
	beq	a0, s1, .LBB1_32
# %bb.30:
	mv	a1, a4
	bnez	a0, .LBB1_7
# %bb.31:
	li	a2, 0
	mv	a1, sp
	li	a7, 135
	li	a3, 8
	li	a0, 2
	#APP
	ecall
	#NO_APP
	li	a1, 13
	j	.LBB1_7
.LBB1_32:
	lui	a0, %hi(.L_MergedGlobals)
	lw	a1, %lo(.L_MergedGlobals)(a0)
	li	a2, 5
	bne	a1, a2, .LBB1_1
# %bb.33:
	lw	a0, %lo(.L_MergedGlobals+4)(a0)
	li	a1, 2
	bne	a0, a1, .LBB1_1
# %bb.34:
	li	a0, 0
	addi	a2, sp, 64
	li	a7, 135
	sd	zero, 64(sp)
	li	a3, 8
	li	a1, 0
	#APP
	ecall
	#NO_APP
	ld	a0, 64(sp)
	ld	a2, 8(sp)
	mv	a1, a4
	bne	a0, a2, .LBB1_7
# %bb.35:
	li	a2, 0
	mv	a1, sp
	li	a4, 2
	li	a7, 135
	li	a3, 8
	mv	a0, a4
	#APP
	ecall
	#NO_APP
	li	a1, 15
	bnez	a0, .LBB1_7
# %bb.36:
	lui	s0, %hi(.L_MergedGlobals)
	lw	a0, %lo(.L_MergedGlobals+4)(s0)
	bne	a0, a4, .LBB1_7
# %bb.37:
	li	a0, 10
	call	self
	lw	a0, %lo(.L_MergedGlobals+4)(s0)
	addi	a0, a0, -3
	snez	a0, a0
	slli	a1, a0, 4
	j	.LBB1_7
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.p2align	1                               # -- Begin function on_usr1
	.type	on_usr1,@function
on_usr1:                                # @on_usr1
# %bb.0:
	call	leave
.Lfunc_end2:
	.size	on_usr1, .Lfunc_end2-on_usr1
                                        # -- End function
	.p2align	1                               # -- Begin function on_usr2
	.type	on_usr2,@function
on_usr2:                                # @on_usr2
# %bb.0:
	lui	a0, %hi(.L_MergedGlobals)
	lw	a1, %lo(.L_MergedGlobals+4)(a0)
	addi	a1, a1, 1
	sw	a1, %lo(.L_MergedGlobals+4)(a0)
	ret
.Lfunc_end3:
	.size	on_usr2, .Lfunc_end3-on_usr2
                                        # -- End function
	.p2align	1                               # -- Begin function out
	.type	out,@function
out:                                    # @out
# %bb.0:
	addi	sp, sp, -32
	sd	ra, 24(sp)                      # 8-byte Folded Spill
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	sd	s1, 8(sp)                       # 8-byte Folded Spill
	mv	a2, a0
	slli	s0, a1, 1
	add	s0, s0, a1
	mv	s1, s0
	#APP
	#NO_APP
	lui	a0, %hi(.L_MergedGlobals+8)
	addi	a0, a0, %lo(.L_MergedGlobals+8)
	mv	a1, a2
	call	sigsetjmp
	beqz	a0, .LBB4_3
# %bb.1:
	beq	s1, s0, .LBB4_4
# %bb.2:
	li	a0, -2
	j	.LBB4_4
.LBB4_3:
	li	a0, 10
	call	self
	li	a0, -1
.LBB4_4:
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	ld	s0, 16(sp)                      # 8-byte Folded Reload
	ld	s1, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 32
	ret
.Lfunc_end4:
	.size	out, .Lfunc_end4-out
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
.Lfunc_end5:
	.size	self, .Lfunc_end5-self
                                        # -- End function
	.p2align	1                               # -- Begin function leave
	.type	leave,@function
leave:                                  # @leave
# %bb.0:
	addi	sp, sp, -16
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	mv	a1, a0
	lui	a0, %hi(.L_MergedGlobals)
	addi	a0, a0, %lo(.L_MergedGlobals)
	lw	a2, 0(a0)
	addi	a2, a2, 1
	sw	a2, 0(a0)
	addi	a0, a0, 8
	call	longjmp
.Lfunc_end6:
	.size	leave, .Lfunc_end6-leave
                                        # -- End function
	.type	.L__const.main.a,@object        # @__const.main.a
	.section	.rodata,"a",@progbits
	.p2align	3, 0x0
.L__const.main.a:
	.quad	on_usr1
	.quad	0                               # 0x0
	.quad	0                               # 0x0
	.size	.L__const.main.a, 24

	.type	.L__const.main.b,@object        # @__const.main.b
	.p2align	3, 0x0
.L__const.main.b:
	.quad	on_usr2
	.quad	0                               # 0x0
	.quad	0                               # 0x0
	.size	.L__const.main.b, 24

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.local	.L_MergedGlobals
	.comm	.L_MergedGlobals,408,8
ran = .L_MergedGlobals
	.size	ran, 4
second = .L_MergedGlobals+4
	.size	second, 4
A = .L_MergedGlobals+8
	.size	A, 400
