# mach-longjmp.c's PART 10 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): one setjmp call that filled two buffers in one activation at two stack pointers, and a jump by the older: a limit, which the core names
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
	addi	sp, sp, -64
	sd	ra, 56(sp)                      # 8-byte Folded Spill
	lui	a0, %hi(.L__const.main.a)
	addi	a0, a0, %lo(.L__const.main.a)
	lui	a1, %hi(.L__const.main.s)
	addi	a1, a1, %lo(.L__const.main.s)
	ld	a2, 0(a0)
	ld	a3, 8(a0)
	ld	a0, 16(a0)
	ld	a4, 0(a1)
	ld	a5, 8(a1)
	ld	a1, 16(a1)
	sd	a2, 32(sp)
	sd	a3, 40(sp)
	sd	a0, 48(sp)
	sd	a4, 8(sp)
	sd	a5, 16(sp)
	sd	a1, 24(sp)
	li	a7, 134
	addi	a1, sp, 32
	li	a3, 8
	li	a0, 10
	li	a2, 0
	#APP
	ecall
	#NO_APP
	li	a4, 1
	bnez	a0, .LBB1_7
# %bb.1:
	li	a7, 132
	addi	a0, sp, 8
	li	a1, 0
	li	a2, 0
	li	a3, 0
	#APP
	ecall
	#NO_APP
	bnez	a0, .LBB1_7
# %bb.2:
	call	twice
	lui	a1, %hi(main.two)
	addi	a1, a1, %lo(main.two)
	ld	a2, 48(a1)
	ld	a3, 448(a1)
	bne	a2, a3, .LBB1_6
# %bb.3:
	ld	a2, 96(a1)
	ld	a3, 496(a1)
	bne	a2, a3, .LBB1_6
# %bb.4:
	ld	a2, 104(a1)
	ld	a1, 504(a1)
	bne	a2, a1, .LBB1_6
# %bb.5:
	li	a4, 7
	j	.LBB1_7
.LBB1_6:
	addi	a0, a0, -5
	snez	a4, a0
	slli	a4, a4, 3
.LBB1_7:
	mv	a0, a4
	ld	ra, 56(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 64
	ret
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        # -- End function
	.p2align	1                               # -- Begin function handler
	.type	handler,@function
handler:                                # @handler
# %bb.0:
	ret
.Lfunc_end2:
	.size	handler, .Lfunc_end2-handler
                                        # -- End function
	.p2align	1                               # -- Begin function twice
	.type	twice,@function
twice:                                  # @twice
# %bb.0:
	addi	sp, sp, -64
	sd	ra, 56(sp)                      # 8-byte Folded Spill
	sd	s0, 48(sp)                      # 8-byte Folded Spill
	sd	s1, 40(sp)                      # 8-byte Folded Spill
	sd	s2, 32(sp)                      # 8-byte Folded Spill
	sd	s3, 24(sp)                      # 8-byte Folded Spill
	sd	s4, 16(sp)                      # 8-byte Folded Spill
	addi	s0, sp, 64
	li	s1, 1
	li	s2, 64
	sw	zero, -52(s0)
	li	s3, 400
	lui	s4, %hi(main.two)
	addi	s4, s4, %lo(main.two)
.LBB3_1:                                # =>This Inner Loop Header: Depth=1
	lw	a0, -52(s0)
	blt	s1, a0, .LBB3_4
# %bb.2:                                #   in Loop: Header=BB3_1 Depth=1
	mv	a0, s2
	#APP
	#NO_APP
	mv	a1, sp
	addi	a0, a0, 15
	andi	a0, a0, -16
	sub	a1, a1, a0
	mv	sp, a1
	lw	a0, -52(s0)
	sb	a0, 0(a1)
	#APP
	#NO_APP
	lw	a0, -52(s0)
	mul	a1, a0, s3
	addi	a0, a0, 1
	sw	a0, -52(s0)
	add	a0, s4, a1
	call	setjmp
	beqz	a0, .LBB3_1
# %bb.3:
	lw	a0, -52(s0)
	addi	sp, s0, -64
	ld	ra, 56(sp)                      # 8-byte Folded Reload
	ld	s0, 48(sp)                      # 8-byte Folded Reload
	ld	s1, 40(sp)                      # 8-byte Folded Reload
	ld	s2, 32(sp)                      # 8-byte Folded Reload
	ld	s3, 24(sp)                      # 8-byte Folded Reload
	ld	s4, 16(sp)                      # 8-byte Folded Reload
	addi	sp, sp, 64
	ret
.LBB3_4:
	li	a0, 5
	sw	a0, -52(s0)
	lui	a0, %hi(main.two)
	addi	a0, a0, %lo(main.two)
	li	a1, 1
	call	longjmp
.Lfunc_end3:
	.size	twice, .Lfunc_end3-twice
                                        # -- End function
	.type	.L__const.main.a,@object        # @__const.main.a
	.section	.rodata,"a",@progbits
	.p2align	3, 0x0
.L__const.main.a:
	.quad	handler
	.quad	134217732                       # 0x8000004
	.quad	0                               # 0x0
	.size	.L__const.main.a, 24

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

	.type	main.two,@object                # @main.two
	.local	main.two
	.comm	main.two,800,8
