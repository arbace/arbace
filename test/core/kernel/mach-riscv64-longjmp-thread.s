# mach-longjmp.c's PART 6 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): two threads that jump beside one another, each to its own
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
	.type	spawn,@function
spawn:
	mv	a4, a2
	mv	a2, a1
	mv	a1, a0
	lui	a0, 849
	addi	a0, a0, -256
	li	a3, 0
	li	a7, 220
	ecall
	beqz	a0, .Ltmp1
	ret
.Ltmp1:
	call	thread
	li	a0, 0
	li	a7, 93
	ecall
	unimp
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
	.globl	thread                          # -- Begin function thread
	.p2align	1
	.type	thread,@function
thread:                                 # @thread
# %bb.0:
	addi	sp, sp, -16
	sd	ra, 8(sp)                       # 8-byte Folded Spill
	sd	s0, 0(sp)                       # 8-byte Folded Spill
	lui	s0, %hi(.L_MergedGlobals)
	addi	s0, s0, %lo(.L_MergedGlobals)
	addi	a0, s0, 16
	li	a1, 1
	call	turns
	beqz	a0, .LBB1_2
# %bb.1:
	li	a0, -1000
	sw	a0, 8(s0)
.LBB1_2:
	ld	ra, 8(sp)                       # 8-byte Folded Reload
	ld	s0, 0(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 16
	ret
.Lfunc_end1:
	.size	thread, .Lfunc_end1-thread
                                        # -- End function
	.p2align	1                               # -- Begin function turns
	.type	turns,@function
turns:                                  # @turns
# %bb.0:
	addi	sp, sp, -48
	sd	ra, 40(sp)                      # 8-byte Folded Spill
	sd	s0, 32(sp)                      # 8-byte Folded Spill
	sd	s1, 24(sp)                      # 8-byte Folded Spill
	sd	s2, 16(sp)                      # 8-byte Folded Spill
	sd	s3, 8(sp)                       # 8-byte Folded Spill
	mv	s1, a1
	mv	s0, a0
	li	a1, 1000
	mulw	s2, s1, a1
	mv	s3, s2
	sw	zero, 4(sp)
	#APP
	#NO_APP
	call	setjmp
	beqz	a0, .LBB2_4
# %bb.1:
	li	a1, 100
	mul	a1, s1, a1
	lw	a2, 4(sp)
	mv	a3, a0
	addw	a1, a1, a2
	li	a0, -1
	bne	a3, a1, .LBB2_7
# %bb.2:
	bne	s3, s2, .LBB2_7
# %bb.3:
	slli	a0, s1, 2
	lui	a1, %hi(.L_MergedGlobals)
	addi	a1, a1, %lo(.L_MergedGlobals)
	add	a0, a0, a1
	lw	a1, 4(a0)
	addi	a1, a1, 1
	sw	a1, 4(a0)
.LBB2_4:
	lw	a0, 4(sp)
	addi	a1, a0, 1
	li	a2, 39
	sw	a1, 4(sp)
	blt	a2, a0, .LBB2_6
# %bb.5:
	li	a7, 124
	li	a1, 0
	li	a2, 0
	li	a0, 0
	li	a3, 0
	#APP
	ecall
	#NO_APP
	lw	a0, 4(sp)
	lui	a1, 419430
	addi	a1, a1, 1639
	mul	a1, a0, a1
	li	a2, 100
	mul	a2, s1, a2
	lw	a3, 4(sp)
	srli	a4, a1, 63
	srai	a1, a1, 33
	add	a1, a1, a4
	slli	a4, a1, 2
	sub	a0, a0, a1
	subw	a1, a0, a4
	addw	a2, a2, a3
	mv	a0, s0
	call	deep
.LBB2_6:
	li	a0, 0
.LBB2_7:
	ld	ra, 40(sp)                      # 8-byte Folded Reload
	ld	s0, 32(sp)                      # 8-byte Folded Reload
	ld	s1, 24(sp)                      # 8-byte Folded Reload
	ld	s2, 16(sp)                      # 8-byte Folded Reload
	ld	s3, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 48
	ret
.Lfunc_end2:
	.size	turns, .Lfunc_end2-turns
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
	lui	s0, %hi(.L_MergedGlobals)
	addi	s0, s0, %lo(.L_MergedGlobals)
	li	s1, 1
	sw	s1, 0(s0)
	lui	a0, %hi(stack+65536)
	addi	a0, a0, %lo(stack+65536)
	mv	a1, s0
	mv	a2, s0
	call	spawn
	bltz	a0, .LBB3_9
# %bb.1:
	addi	a0, s0, 416
	li	a1, 0
	call	turns
	beqz	a0, .LBB3_3
# %bb.2:
	li	s1, 2
	j	.LBB3_9
.LBB3_3:
	lui	a4, %hi(.L_MergedGlobals)
	lw	a0, %lo(.L_MergedGlobals)(a4)
	beqz	a0, .LBB3_6
# %bb.4:
	li	a7, 124
	li	a1, 0
	li	a2, 0
	li	a3, 0
.LBB3_5:                                # =>This Inner Loop Header: Depth=1
	li	a0, 0
	#APP
	ecall
	#NO_APP
	lw	a0, %lo(.L_MergedGlobals)(a4)
	bnez	a0, .LBB3_5
.LBB3_6:
	lw	a0, %lo(.L_MergedGlobals+4)(a4)
	li	a1, 40
	bne	a0, a1, .LBB3_8
# %bb.7:
	lw	a0, 8(s0)
	addi	a0, a0, -40
	snez	s1, a0
	slli	s1, s1, 2
	j	.LBB3_9
.LBB3_8:
	li	s1, 3
.LBB3_9:
	mv	a0, s1
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	ld	s0, 16(sp)                      # 8-byte Folded Reload
	ld	s1, 8(sp)                       # 8-byte Folded Reload
	addi	sp, sp, 32
	ret
.Lfunc_end3:
	.size	main, .Lfunc_end3-main
                                        # -- End function
	.p2align	1                               # -- Begin function deep
	.type	deep,@function
deep:                                   # @deep
# %bb.0:
	addi	sp, sp, -32
	sd	ra, 24(sp)                      # 8-byte Folded Spill
	lui	a3, 349525
	addi	a3, a3, 1366
	mul	a3, a1, a3
	srli	a4, a3, 63
	srli	a3, a3, 32
	add	a3, a3, a4
	slli	a4, a3, 1
	sub	a3, a1, a3
	subw	a3, a3, a4
	slli	a3, a3, 3
	mv	a4, sp
	add	a3, a3, a4
	sd	a1, 0(a3)
	beqz	a1, .LBB4_2
# %bb.1:
	addiw	a1, a1, -1
	call	deep
	lui	a0, %hi(.L_MergedGlobals)
	li	a1, -1
	sw	a1, %lo(.L_MergedGlobals+4)(a0)
	ld	a0, 0(sp)
	addi	a0, a0, 1
	sd	a0, 0(sp)
	ld	ra, 24(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 32
	ret
.LBB4_2:
	li	a7, 124
	mv	a4, a2
	li	a2, 0
	mv	a5, a0
	li	a0, 0
	li	a3, 0
	#APP
	ecall
	#NO_APP
	mv	a0, a5
	mv	a1, a4
	call	longjmp
.Lfunc_end4:
	.size	deep, .Lfunc_end4-deep
                                        # -- End function
	.type	stack,@object                   # @stack
	.local	stack
	.comm	stack,65536,16
	.type	.L_MergedGlobals,@object        # @_MergedGlobals
	.local	.L_MergedGlobals
	.comm	.L_MergedGlobals,816,8
tid = .L_MergedGlobals
	.size	tid, 4
sum = .L_MergedGlobals+4
	.size	sum, 8
B = .L_MergedGlobals+16
	.size	B, 400
A = .L_MergedGlobals+416
	.size	A, 400
