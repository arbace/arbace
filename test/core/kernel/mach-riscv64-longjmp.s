# mach-longjmp.c's PART 1 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.13): a jump over 0, 1 and 5 frames, a value of 0, one buffer three times, six frames' buffers, through a pointer, two landings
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
	addi	sp, sp, -32
	sd	ra, 24(sp)                      # 8-byte Folded Spill
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	sd	s1, 8(sp)                       # 8-byte Folded Spill
	li	a1, 4
	li	a2, 21
	li	a0, 0
	li	s0, 4
	call	over
	bne	a0, s0, .LBB1_12
# %bb.1:
	li	a0, 1
	li	a1, 6
	li	a2, 22
	li	s0, 6
	call	over
	bne	a0, s0, .LBB1_13
# %bb.2:
	li	a0, 5
	li	a1, 7
	li	a2, 23
	li	s0, 7
	call	over
	bne	a0, s0, .LBB1_14
# %bb.3:
	li	a0, 1
	li	a2, 24
	li	a1, 0
	li	s0, 1
	call	over
	bne	a0, s0, .LBB1_15
# %bb.4:
	li	a0, 3
	li	a1, -9
	li	a2, 25
	li	s0, 3
	li	s1, -9
	call	over
	bne	a0, s1, .LBB1_16
# %bb.5:
	call	twice
	bne	a0, s0, .LBB1_17
# %bb.6:
	li	a1, 1
	li	a2, 6
	li	a0, 0
	call	nest
	li	a1, 610
	bne	a0, a1, .LBB1_18
# %bb.7:
	li	a1, 1
	li	a2, 3
	li	a0, 0
	call	nest
	li	a1, 307
	bne	a0, a1, .LBB1_19
# %bb.8:
	li	a1, 1
	li	a2, 1
	li	a0, 0
	call	nest
	li	a1, 105
	bne	a0, a1, .LBB1_20
# %bb.9:
	call	two
	li	a1, 4
	bne	a0, a1, .LBB1_21
# %bb.10:
	call	again
	mv	a1, a0
	li	a0, 11
	bne	a1, a0, .LBB1_22
# %bb.11:
	lui	a0, %hi(.L_MergedGlobals)
	lw	a0, %lo(.L_MergedGlobals)(a0)
	seqz	a0, a0
	addi	a0, a0, -1
	andi	a0, a0, 12
	j	.LBB1_22
.LBB1_12:
	li	a0, 1
	j	.LBB1_22
.LBB1_13:
	li	a0, 2
	j	.LBB1_22
.LBB1_14:
	li	a0, 3
	j	.LBB1_22
.LBB1_15:
	li	a0, 4
	j	.LBB1_22
.LBB1_16:
	li	a0, 5
	j	.LBB1_22
.LBB1_17:
	li	a0, 6
	j	.LBB1_22
.LBB1_18:
	li	a0, 7
	j	.LBB1_22
.LBB1_19:
	li	a0, 8
	j	.LBB1_22
.LBB1_20:
	li	a0, 9
	j	.LBB1_22
.LBB1_21:
	li	a0, 10
.LBB1_22:
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	ld	s0, 16(sp)                      # 8-byte Folded Reload
	ld	s1, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 32
	ret
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.p2align	1                               # -- Begin function over
	.type	over,@function
over:                                   # @over
# %bb.0:
	addi	sp, sp, -64
	sd	ra, 56(sp)                      # 8-byte Folded Spill
	sd	s0, 48(sp)                      # 8-byte Folded Spill
	sd	s1, 40(sp)                      # 8-byte Folded Spill
	sd	s2, 32(sp)                      # 8-byte Folded Spill
	sd	s3, 24(sp)                      # 8-byte Folded Spill
	sd	s4, 16(sp)                      # 8-byte Folded Spill
	sd	s5, 8(sp)                       # 8-byte Folded Spill
	mv	s0, a2
	mv	s2, a1
	mv	s1, a0
	slli	s3, a2, 2
	add	s3, s3, a2
	mv	s5, s3
	mv	s4, a2
	#APP
	#NO_APP
	#APP
	#NO_APP
	sw	zero, 4(sp)
	lui	a0, %hi(.L_MergedGlobals+16)
	addi	a0, a0, %lo(.L_MergedGlobals+16)
	call	setjmp
	lw	a1, 4(sp)
	addi	a1, a1, 1
	sw	a1, 4(sp)
	beqz	a0, .LBB2_5
# %bb.1:
	lw	a2, 4(sp)
	li	a3, 2
	li	a1, -2
	bne	a2, a3, .LBB2_6
# %bb.2:
	bne	s5, s3, .LBB2_6
# %bb.3:
	li	a2, 1021
	slli	a2, a2, 52
	fcvt.d.l	fa5, s4
	fmv.d.x	fa4, a2
	li	a2, 1025
	fmul.d	fa5, fa5, fa4
	slli	a2, a2, 52
	fmv.d.x	fa4, a2
	fmul.d	fa5, fa5, fa4
	fcvt.d.lu	fa4, s0
	feq.d	a2, fa5, fa4
	beqz	a2, .LBB2_6
# %bb.4:
	mv	a1, a0
	j	.LBB2_6
.LBB2_5:
	addi	a2, s0, 1
	addi	a3, s0, 2
	mv	a0, s1
	mv	a1, s2
	call	deep
	li	a1, -1
.LBB2_6:
	mv	a0, a1
	ld	ra, 56(sp)                      # 8-byte Folded Reload
	ld	s0, 48(sp)                      # 8-byte Folded Reload
	ld	s1, 40(sp)                      # 8-byte Folded Reload
	ld	s2, 32(sp)                      # 8-byte Folded Reload
	ld	s3, 24(sp)                      # 8-byte Folded Reload
	ld	s4, 16(sp)                      # 8-byte Folded Reload
	ld	s5, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 64
	ret
.Lfunc_end2:
	.size	over, .Lfunc_end2-over
                                        # -- End function
	.p2align	1                               # -- Begin function twice
	.type	twice,@function
twice:                                  # @twice
# %bb.0:
	addi	sp, sp, -16
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	sw	zero, 4(sp)
	lui	a0, %hi(.L_MergedGlobals+16)
	addi	a0, a0, %lo(.L_MergedGlobals+16)
	call	setjmp
	lw	a1, 4(sp)
	bne	a0, a1, .LBB3_4
# %bb.1:
	lw	a0, 4(sp)
	li	a1, 2
	blt	a1, a0, .LBB3_3
# %bb.2:
	lw	a0, 4(sp)
	addi	a0, a0, 1
	sw	a0, 4(sp)
	lw	a0, 4(sp)
	lw	a1, 4(sp)
	li	a2, 7
	li	a3, 9
	call	deep
.LBB3_3:
	lw	a0, 4(sp)
	j	.LBB3_5
.LBB3_4:
	li	a0, -1
.LBB3_5:
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 16
	ret
.Lfunc_end3:
	.size	twice, .Lfunc_end3-twice
                                        # -- End function
	.p2align	1                               # -- Begin function nest
	.type	nest,@function
nest:                                   # @nest
# %bb.0:
	addi	sp, sp, -448
	sd	ra, 440(sp)                     # 8-byte Folded Spill
	sd	s0, 432(sp)                     # 8-byte Folded Spill
	sd	s1, 424(sp)                     # 8-byte Folded Spill
	mv	s1, a2
	mv	s0, a1
	sw	a1, 416(sp)
	sd	a0, 408(sp)
	addi	a0, sp, 8
	call	setjmp
	beqz	a0, .LBB4_2
# %bb.1:
	li	a1, 100
	mul	a1, s0, a1
	addw	a0, a0, a1
	j	.LBB4_4
.LBB4_2:
	li	a1, 6
	beq	s0, a1, .LBB4_5
# %bb.3:
	addiw	a1, s0, 1
	addi	a0, sp, 8
	mv	a2, s1
	call	nest
	addiw	a0, a0, 1
.LBB4_4:
	ld	ra, 440(sp)                     # 8-byte Folded Reload
	ld	s0, 432(sp)                     # 8-byte Folded Reload
	ld	s1, 424(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 448
	ret
.LBB4_5:
	lw	a1, 416(sp)
	addi	a0, sp, 8
	beq	a1, s1, .LBB4_8
# %bb.6:
	addi	a1, sp, 8
.LBB4_7:                                # =>This Inner Loop Header: Depth=1
	ld	a1, 400(a1)
	lw	a3, 408(a1)
	mv	a0, a1
	bne	a3, s1, .LBB4_7
.LBB4_8:
	li	a1, 5
	call	longjmp
.Lfunc_end4:
	.size	nest, .Lfunc_end4-nest
                                        # -- End function
	.p2align	1                               # -- Begin function two
	.type	two,@function
two:                                    # @two
# %bb.0:
	addi	sp, sp, -16
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	lui	a0, %hi(.L_MergedGlobals+16)
	addi	a0, a0, %lo(.L_MergedGlobals+16)
	call	setjmp
	mv	a1, a0
	bnez	a0, .LBB5_2
# %bb.1:
	call	inner
	li	a1, -1
.LBB5_2:
	mv	a0, a1
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 16
	ret
.Lfunc_end5:
	.size	two, .Lfunc_end5-two
                                        # -- End function
	.p2align	1                               # -- Begin function again
	.type	again,@function
again:                                  # @again
# %bb.0:
	addi	sp, sp, -32
	sd	ra, 24(sp)                      # 8-byte Folded Spill
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	sd	s1, 8(sp)                       # 8-byte Folded Spill
	sw	zero, 4(sp)
	lui	s1, %hi(.L_MergedGlobals)
	addi	s1, s1, %lo(.L_MergedGlobals)
	addi	a0, s1, 16
	call	setjmp
	mv	s0, a0
	bnez	a0, .LBB6_2
# %bb.1:
	li	a0, 2
	li	a1, 11
	li	a2, 1
	li	a3, 1
	call	deep
.LBB6_2:
	lw	a0, 4(sp)
	slli	a1, a0, 1
	slli	a0, a0, 3
	addi	s0, s0, -11
	add	a0, a0, a1
	seqz	a1, s0
	or	a0, a0, a1
	sw	a0, 4(sp)
	addi	a0, s1, 416
	call	setjmp
	beqz	a0, .LBB6_4
# %bb.3:
	lw	a1, 4(sp)
	slli	a2, a1, 1
	slli	a1, a1, 3
	addi	a0, a0, -12
	add	a1, a1, a2
	seqz	a0, a0
	or	a0, a0, a1
	sw	a0, 4(sp)
	lw	a0, 4(sp)
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	ld	s0, 16(sp)                      # 8-byte Folded Reload
	ld	s1, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 32
	ret
.LBB6_4:
	li	a0, 12
	call	jump_b
.Lfunc_end6:
	.size	again, .Lfunc_end6-again
                                        # -- End function
	.p2align	1                               # -- Begin function deep
	.type	deep,@function
deep:                                   # @deep
# %bb.0:
	addi	sp, sp, -32
	sd	ra, 24(sp)                      # 8-byte Folded Spill
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	sd	s1, 8(sp)                       # 8-byte Folded Spill
	sd	s2, 0(sp)                       # 8-byte Folded Spill
	mv	s1, a1
	beqz	a0, .LBB7_2
# %bb.1:
	mv	s2, a3
	mv	s0, a2
	addiw	a4, a0, -1
	mv	a1, s1
	slli	a2, a2, 1
	#APP
	#NO_APP
	add	a0, a0, s0
	add	a2, a2, a0
	xor	a3, a3, s0
	mv	a0, a4
	call	deep
	mul	a1, s2, s0
	lui	a2, %hi(.L_MergedGlobals)
	lw	a3, %lo(.L_MergedGlobals)(a2)
	#APP
	#NO_APP
	add	a0, a0, s1
	add	a0, a0, s0
	add	a0, a0, a1
	addi	a3, a3, 1
	sw	a3, %lo(.L_MergedGlobals)(a2)
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	ld	s0, 16(sp)                      # 8-byte Folded Reload
	ld	s1, 8(sp)                       # 8-byte Folded Reload
	ld	s2, 0(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 32
	ret
.LBB7_2:
	lui	a0, %hi(.L_MergedGlobals+16)
	addi	a0, a0, %lo(.L_MergedGlobals+16)
	sext.w	a1, s1
	call	longjmp
.Lfunc_end7:
	.size	deep, .Lfunc_end7-deep
                                        # -- End function
	.p2align	1                               # -- Begin function inner
	.type	inner,@function
inner:                                  # @inner
# %bb.0:
	addi	sp, sp, -32
	sd	ra, 24(sp)                      # 8-byte Folded Spill
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	sd	s1, 8(sp)                       # 8-byte Folded Spill
	lui	s1, %hi(.L_MergedGlobals)
	addi	s1, s1, %lo(.L_MergedGlobals)
	addi	a0, s1, 416
	call	setjmp
	mv	s0, a0
	bnez	a0, .LBB8_2
# %bb.1:
	lui	a0, %hi(jump_b)
	addi	a0, a0, %lo(jump_b)
	sd	a0, 8(s1)
	ld	a1, 8(s1)
	li	a0, 3
	jalr	a1
.LBB8_2:
	lui	a0, %hi(jump_a)
	addi	a0, a0, %lo(jump_a)
	sd	a0, 8(s1)
	ld	a1, 8(s1)
	addiw	a0, s0, 1
	jalr	a1
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	ld	s0, 16(sp)                      # 8-byte Folded Reload
	ld	s1, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 32
	ret
.Lfunc_end8:
	.size	inner, .Lfunc_end8-inner
                                        # -- End function
	.p2align	1                               # -- Begin function jump_b
	.type	jump_b,@function
jump_b:                                 # @jump_b
# %bb.0:
	addi	sp, sp, -16
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	lui	a2, %hi(.L_MergedGlobals+416)
	addi	a2, a2, %lo(.L_MergedGlobals+416)
	sext.w	a1, a0
	mv	a0, a2
	call	longjmp
.Lfunc_end9:
	.size	jump_b, .Lfunc_end9-jump_b
                                        # -- End function
	.p2align	1                               # -- Begin function jump_a
	.type	jump_a,@function
jump_a:                                 # @jump_a
# %bb.0:
	addi	sp, sp, -16
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	lui	a2, %hi(.L_MergedGlobals+16)
	addi	a2, a2, %lo(.L_MergedGlobals+16)
	sext.w	a1, a0
	mv	a0, a2
	call	longjmp
.Lfunc_end10:
	.size	jump_a, .Lfunc_end10-jump_a
                                        # -- End function
	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.local	.L_MergedGlobals
	.comm	.L_MergedGlobals,816,8
came_back = .L_MergedGlobals
	.size	came_back, 4
through = .L_MergedGlobals+8
	.size	through, 8
A = .L_MergedGlobals+16
	.size	A, 400
B = .L_MergedGlobals+416
	.size	B, 400
