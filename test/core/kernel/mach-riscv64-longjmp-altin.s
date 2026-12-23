# mach-longjmp.c's PART 8 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): the handlers' stack an array of main's frame, one function's activations on both stacks, a jump from the one to the other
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
	addi	sp, sp, -496
	sd	ra, 488(sp)                     # 8-byte Folded Spill
	sd	s0, 480(sp)                     # 8-byte Folded Spill
	sd	s1, 472(sp)                     # 8-byte Folded Spill
	lui	a0, 16
	addi	a0, a0, -400
	sub	sp, sp, a0
	lui	a0, %hi(.L__const.main.a)
	addi	a0, a0, %lo(.L__const.main.a)
	ld	a1, 0(a0)
	ld	a2, 8(a0)
	ld	a0, 16(a0)
	addi	a3, sp, 64
	lui	a4, 16
	sd	a3, 16(sp)
	sd	zero, 24(sp)
	sd	a4, 32(sp)
	sd	a1, 40(sp)
	sd	a2, 48(sp)
	sd	a0, 56(sp)
	sd	zero, 8(sp)
	li	a7, 134
	addi	a1, sp, 40
	li	a3, 8
	li	a0, 10
	li	a2, 0
	#APP
	ecall
	#NO_APP
	li	s0, 1
	bnez	a0, .LBB1_8
# %bb.1:
	li	a7, 132
	addi	a0, sp, 16
	li	a1, 0
	li	a2, 0
	li	a3, 0
	#APP
	ecall
	#NO_APP
	bnez	a0, .LBB1_8
# %bb.2:
	li	a0, 5
	li	a1, 0
	call	plain
	li	a1, 4
	bne	a0, a1, .LBB1_6
# %bb.3:
	lui	a0, %hi(.L_MergedGlobals)
	lw	a0, %lo(.L_MergedGlobals)(a0)
	li	a1, 6
	bne	a0, a1, .LBB1_7
# %bb.4:
	li	a7, 135
	addi	a1, sp, 8
	li	a3, 8
	li	a0, 2
	li	a2, 0
	#APP
	ecall
	#NO_APP
	beqz	a0, .LBB1_9
# %bb.5:
	li	s0, 4
	j	.LBB1_8
.LBB1_6:
	li	s0, 2
	j	.LBB1_8
.LBB1_7:
	li	s0, 3
.LBB1_8:
	mv	a0, s0
	lui	a1, 16
	addi	a1, a1, -400
	add	sp, sp, a1
	ld	ra, 488(sp)                     # 8-byte Folded Reload
	ld	s0, 480(sp)                     # 8-byte Folded Reload
	ld	s1, 472(sp)                     # 8-byte Folded Reload
	addi	sp, sp, 496
	ret
.LBB1_9:
	lui	s1, %hi(.L_MergedGlobals)
	li	a0, 1
	sw	a0, %lo(.L_MergedGlobals+4)(s1)
	sw	zero, %lo(.L_MergedGlobals)(s1)
	li	a0, 5
	li	a1, 0
	li	s0, 5
	call	masked
	bne	a0, s0, .LBB1_8
# %bb.10:
	lw	a0, %lo(.L_MergedGlobals)(s1)
	li	s0, 6
	bne	a0, s0, .LBB1_8
# %bb.11:
	li	a0, 6
	li	a1, 0
	call	masked
	addi	a0, a0, -5
	seqz	a0, a0
	addi	a0, a0, -1
	andi	s0, a0, 7
	j	.LBB1_8
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.p2align	1                               # -- Begin function handler
	.type	handler,@function
handler:                                # @handler
# %bb.0:
	addi	sp, sp, -16
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	call	inner
	lui	a1, %hi(.L_MergedGlobals)
	sw	a0, %lo(.L_MergedGlobals)(a1)
	lw	a0, %lo(.L_MergedGlobals+4)(a1)
	beqz	a0, .LBB2_2
# %bb.1:
	li	a0, 8
	li	a1, 1
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 16
	tail	masked
.LBB2_2:
	li	a0, 8
	li	a1, 1
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 16
	tail	plain
.Lfunc_end2:
	.size	handler, .Lfunc_end2-handler
                                        # -- End function
	.p2align	1                               # -- Begin function plain
	.type	plain,@function
plain:                                  # @plain
# %bb.0:
	addi	sp, sp, -48
	sd	ra, 40(sp)                      # 8-byte Folded Spill
	sd	s0, 32(sp)                      # 8-byte Folded Spill
	sd	s1, 24(sp)                      # 8-byte Folded Spill
	sd	s2, 16(sp)                      # 8-byte Folded Spill
	sd	s3, 8(sp)                       # 8-byte Folded Spill
	mv	s0, a1
	li	a1, 11
	mul	s1, a0, a1
	mv	s2, s1
	#APP
	#NO_APP
	beqz	s0, .LBB3_2
# %bb.1:
	li	a0, 8
	j	.LBB3_3
.LBB3_2:
	li	a0, 408
.LBB3_3:
	lui	s3, %hi(.L_MergedGlobals)
	addi	s3, s3, %lo(.L_MergedGlobals)
	add	a0, a0, s3
	call	setjmp
	beqz	a0, .LBB3_6
# %bb.4:
	beq	s2, s1, .LBB3_8
# %bb.5:
	li	a0, -2
	j	.LBB3_8
.LBB3_6:
	bnez	s0, .LBB3_9
# %bb.7:
	call	self
	li	a0, -1
.LBB3_8:
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	ld	s0, 32(sp)                      # 8-byte Folded Reload
	ld	s1, 24(sp)                      # 8-byte Folded Reload
	ld	s2, 16(sp)                      # 8-byte Folded Reload
	ld	s3, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 48
	ret
.LBB3_9:
	addi	a0, s3, 408
	li	a1, 4
	call	longjmp
.Lfunc_end3:
	.size	plain, .Lfunc_end3-plain
                                        # -- End function
	.p2align	1                               # -- Begin function masked
	.type	masked,@function
masked:                                 # @masked
# %bb.0:
	addi	sp, sp, -48
	sd	ra, 40(sp)                      # 8-byte Folded Spill
	sd	s0, 32(sp)                      # 8-byte Folded Spill
	sd	s1, 24(sp)                      # 8-byte Folded Spill
	sd	s2, 16(sp)                      # 8-byte Folded Spill
	sd	s3, 8(sp)                       # 8-byte Folded Spill
	mv	s0, a1
	li	a1, 13
	mul	s1, a0, a1
	mv	s2, s1
	#APP
	#NO_APP
	beqz	s0, .LBB4_2
# %bb.1:
	li	a0, 8
	j	.LBB4_3
.LBB4_2:
	li	a0, 408
.LBB4_3:
	lui	s3, %hi(.L_MergedGlobals)
	addi	s3, s3, %lo(.L_MergedGlobals)
	add	a0, a0, s3
	li	a1, 1
	call	sigsetjmp
	beqz	a0, .LBB4_6
# %bb.4:
	beq	s2, s1, .LBB4_8
# %bb.5:
	li	a0, -2
	j	.LBB4_8
.LBB4_6:
	bnez	s0, .LBB4_9
# %bb.7:
	call	self
	li	a0, -1
.LBB4_8:
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	ld	s0, 32(sp)                      # 8-byte Folded Reload
	ld	s1, 24(sp)                      # 8-byte Folded Reload
	ld	s2, 16(sp)                      # 8-byte Folded Reload
	ld	s3, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 48
	ret
.LBB4_9:
	addi	a0, s3, 408
	li	a1, 5
	call	longjmp
.Lfunc_end4:
	.size	masked, .Lfunc_end4-masked
                                        # -- End function
	.p2align	1                               # -- Begin function inner
	.type	inner,@function
inner:                                  # @inner
# %bb.0:
	addi	sp, sp, -32
	sd	ra, 24(sp)                      # 8-byte Folded Spill
	sd	s0, 16(sp)                      # 8-byte Folded Spill
	sd	s1, 8(sp)                       # 8-byte Folded Spill
	sd	s2, 0(sp)                       # 8-byte Folded Spill
	li	s1, 21
	mv	s2, s1
	#APP
	#NO_APP
	lui	s0, %hi(.L_MergedGlobals+8)
	addi	s0, s0, %lo(.L_MergedGlobals+8)
	mv	a0, s0
	call	setjmp
	beqz	a0, .LBB5_4
# %bb.1:
	beq	s2, s1, .LBB5_3
# %bb.2:
	li	a0, -2
.LBB5_3:
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	ld	s0, 16(sp)                      # 8-byte Folded Reload
	ld	s1, 8(sp)                       # 8-byte Folded Reload
	ld	s2, 0(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 32
	ret
.LBB5_4:
	li	a1, 6
	mv	a0, s0
	call	longjmp
.Lfunc_end5:
	.size	inner, .Lfunc_end5-inner
                                        # -- End function
	.p2align	1                               # -- Begin function self
	.type	self,@function
self:                                   # @self
# %bb.0:
	li	a1, 0
	li	a2, 0
	li	a0, 0
	li	a3, 0
	li	a7, 172
	#APP
	ecall
	#NO_APP
	li	a7, 129
	li	a1, 10
	li	a2, 0
	li	a3, 0
	#APP
	ecall
	#NO_APP
	ret
.Lfunc_end6:
	.size	self, .Lfunc_end6-self
                                        # -- End function
	.type	.L__const.main.a,@object        # @__const.main.a
	.section	.rodata,"a",@progbits
	.p2align	3, 0x0
.L__const.main.a:
	.quad	handler
	.quad	134217732                       # 0x8000004
	.quad	0                               # 0x0
	.size	.L__const.main.a, 24

	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.local	.L_MergedGlobals
	.comm	.L_MergedGlobals,808,8
stayed = .L_MergedGlobals
	.size	stayed, 4
saves = .L_MergedGlobals+4
	.size	saves, 4
B = .L_MergedGlobals+8
	.size	B, 400
A = .L_MergedGlobals+408
	.size	A, 400
