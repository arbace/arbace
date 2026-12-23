# mach-longjmp.c's PART 9 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): the same array, and a jump to a landing that a handler left behind there: the core names it
# exit: 3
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
	li	a0, 0
	tail	both
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.p2align	1                               # -- Begin function both
	.type	both,@function
both:                                   # @both
# %bb.0:
	addi	sp, sp, -64
	sd	ra, 56(sp)                      # 8-byte Folded Spill
	sd	s0, 48(sp)                      # 8-byte Folded Spill
	addi	s0, sp, 64
	lui	a1, 16
	beqz	a0, .LBB2_2
# %bb.1:
	li	a1, 16
.LBB2_2:
	#APP
	#NO_APP
	addi	a1, a1, 15
	andi	a1, a1, -16
	mv	a2, sp
	sub	a1, a2, a1
	mv	sp, a1
	beqz	a0, .LBB2_5
# %bb.3:
	lui	a0, %hi(A)
	addi	a0, a0, %lo(A)
	call	setjmp
	beqz	a0, .LBB2_8
# %bb.4:
	li	a1, 0
	li	a7, 94
	li	a0, 3
	li	a2, 0
	li	a3, 0
	#APP
	ecall
	#NO_APP
	li	a0, 4
	j	.LBB2_8
.LBB2_5:
	li	a2, 0
	lui	a0, %hi(.L__const.both.a)
	addi	a0, a0, %lo(.L__const.both.a)
	ld	a3, 0(a0)
	ld	a4, 8(a0)
	ld	a0, 16(a0)
	lui	a5, 16
	sd	a1, -64(s0)
	sd	zero, -56(s0)
	sd	a5, -48(s0)
	sd	a3, -40(s0)
	sd	a4, -32(s0)
	sd	a0, -24(s0)
	addi	a1, s0, -40
	li	a7, 134
	li	a3, 8
	li	a0, 10
	#APP
	ecall
	#NO_APP
	bnez	a0, .LBB2_7
# %bb.6:
	li	a1, 0
	addi	a0, s0, -64
	li	a7, 132
	li	a2, 0
	li	a3, 0
	#APP
	ecall
	#NO_APP
	beqz	a0, .LBB2_9
.LBB2_7:
	li	a0, 1
.LBB2_8:
	addi	sp, s0, -64
	ld	ra, 56(sp)                      # 8-byte Folded Reload
	ld	s0, 48(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 64
	ret
.LBB2_9:
	li	a2, 0
	li	a7, 172
	li	a1, 0
	li	a3, 0
	#APP
	ecall
	#NO_APP
	li	a7, 129
	li	a1, 10
	li	a3, 0
	#APP
	ecall
	#NO_APP
	lui	a0, %hi(A)
	addi	a0, a0, %lo(A)
	li	a1, 1
	call	longjmp
.Lfunc_end2:
	.size	both, .Lfunc_end2-both
                                        # -- End function
	.p2align	1                               # -- Begin function handler
	.type	handler,@function
handler:                                # @handler
# %bb.0:
	li	a0, 1
	tail	both
.Lfunc_end3:
	.size	handler, .Lfunc_end3-handler
                                        # -- End function
	.type	.L__const.both.a,@object        # @__const.both.a
	.section	.rodata,"a",@progbits
	.p2align	3, 0x0
.L__const.both.a:
	.quad	handler
	.quad	134217732                       # 0x8000004
	.quad	0                               # 0x0
	.size	.L__const.both.a, 24

	.type	A,@object                       # @A
	.local	A
	.comm	A,400,8
