# allmach.31.c as clang 23.1.5 compiles it (the set's flags, -S), but for its .file, .ident, .note and .addrsig (doc/core/SPEC.md §47.10): vector code of -O3 (bif, dup, movi, mvni)
# exit: 0
# judge: cpu
# stdout: "31.1 79e829285977c8c7\n31.2 edbc1c423802fbde\n31.3 ae94936d8c08a712\n31.4 0090fa8229706e37\n31.5 02e9a8e36239d102\n31.6 7b97869dafcb5c9b\n31.99 7b97869dafcb5c9b\n"
                                        // Start of file scope inline assembly
	.text
	.globl	_start
	.type	_start,@function
_start:
	mov	x29, #0                         // =0x0
	mov	x30, #0                         // =0x0
	bl	main
	mov	x8, #94                         // =0x5e
	svc	#0
	brk	#0x1
.Ltmp0:
	.size	_start, .Ltmp0-_start
                                        // End of file scope inline assembly
	.globl	memcpy                          // -- Begin function memcpy
	.p2align	2
	.type	memcpy,@function
memcpy:                                 // @memcpy
// %bb.0:
	cbz	x2, .LBB0_13
// %bb.1:
	cmp	x2, #8
	b.hs	.LBB0_3
// %bb.2:
	mov	x8, x1
	mov	x10, x0
	mov	x9, x2
	b	.LBB0_12
.LBB0_3:
	cmp	x2, #32
	b.hs	.LBB0_5
// %bb.4:
	mov	x11, xzr
	b	.LBB0_9
.LBB0_5:
	and	x11, x2, #0xffffffffffffffe0
	and	x12, x2, #0x18
	and	x9, x2, #0x1f
	add	x8, x1, x11
	add	x10, x0, x11
	add	x13, x0, #16
	add	x14, x1, #16
	and	x15, x2, #0xffffffffffffffe0
.LBB0_6:                                // =>This Inner Loop Header: Depth=1
	ldp	q0, q1, [x14, #-16]
	subs	x15, x15, #32
	add	x14, x14, #32
	stp	q0, q1, [x13, #-16]
	add	x13, x13, #32
	b.ne	.LBB0_6
// %bb.7:
	cmp	x2, x11
	b.eq	.LBB0_13
// %bb.8:
	cbz	x12, .LBB0_12
.LBB0_9:
	and	x12, x2, #0xfffffffffffffff8
	and	x9, x2, #0x7
	add	x14, x0, x11
	add	x8, x1, x12
	add	x10, x0, x12
	sub	x13, x11, x12
	add	x11, x1, x11
.LBB0_10:                               // =>This Inner Loop Header: Depth=1
	ldr	d0, [x11], #8
	adds	x13, x13, #8
	str	d0, [x14], #8
	b.ne	.LBB0_10
// %bb.11:
	cmp	x2, x12
	b.eq	.LBB0_13
.LBB0_12:                               // =>This Inner Loop Header: Depth=1
	ldrb	w11, [x8], #1
	subs	x9, x9, #1
	strb	w11, [x10], #1
	b.ne	.LBB0_12
.LBB0_13:
	ret
.Lfunc_end0:
	.size	memcpy, .Lfunc_end0-memcpy
                                        // -- End function
	.globl	memmove                         // -- Begin function memmove
	.p2align	2
	.type	memmove,@function
memmove:                                // @memmove
// %bb.0:
	subs	x8, x0, x1
	b.hs	.LBB1_4
// %bb.1:
	cbz	x2, .LBB1_28
// %bb.2:
	sub	x8, x1, x0
	cmn	x8, #32
	ccmp	x2, #8, #0, ls
	b.hs	.LBB1_7
// %bb.3:
	mov	x8, x1
	mov	x10, x0
	mov	x9, x2
	b	.LBB1_18
.LBB1_4:
	cbz	x2, .LBB1_28
// %bb.5:
	cmn	x8, #32
	ccmp	x2, #8, #0, ls
	b.hs	.LBB1_9
// %bb.6:
	mov	x8, x2
	b	.LBB1_26
.LBB1_7:
	cmp	x2, #32
	b.hs	.LBB1_11
// %bb.8:
	mov	x11, xzr
	b	.LBB1_15
.LBB1_9:
	cmp	x2, #32
	b.hs	.LBB1_19
// %bb.10:
	mov	x9, xzr
	b	.LBB1_23
.LBB1_11:
	and	x11, x2, #0xffffffffffffffe0
	and	x12, x2, #0x18
	and	x9, x2, #0x1f
	add	x8, x1, x11
	add	x10, x0, x11
	add	x13, x0, #16
	add	x14, x1, #16
	and	x15, x2, #0xffffffffffffffe0
.LBB1_12:                               // =>This Inner Loop Header: Depth=1
	ldp	q0, q1, [x14, #-16]
	subs	x15, x15, #32
	add	x14, x14, #32
	stp	q0, q1, [x13, #-16]
	add	x13, x13, #32
	b.ne	.LBB1_12
// %bb.13:
	cmp	x2, x11
	b.eq	.LBB1_28
// %bb.14:
	cbz	x12, .LBB1_18
.LBB1_15:
	and	x12, x2, #0xfffffffffffffff8
	and	x9, x2, #0x7
	add	x14, x0, x11
	add	x8, x1, x12
	add	x10, x0, x12
	sub	x13, x11, x12
	add	x11, x1, x11
.LBB1_16:                               // =>This Inner Loop Header: Depth=1
	ldr	d0, [x11], #8
	adds	x13, x13, #8
	str	d0, [x14], #8
	b.ne	.LBB1_16
// %bb.17:
	cmp	x2, x12
	b.eq	.LBB1_28
.LBB1_18:                               // =>This Inner Loop Header: Depth=1
	ldrb	w11, [x8], #1
	subs	x9, x9, #1
	strb	w11, [x10], #1
	b.ne	.LBB1_18
	b	.LBB1_28
.LBB1_19:
	sub	x12, x2, #16
	and	x10, x2, #0x18
	and	x9, x2, #0xffffffffffffffe0
	and	x8, x2, #0x1f
	add	x11, x1, x12
	add	x12, x0, x12
	and	x13, x2, #0xffffffffffffffe0
.LBB1_20:                               // =>This Inner Loop Header: Depth=1
	ldp	q1, q0, [x11, #-16]
	sub	x13, x13, #32
	sub	x11, x11, #32
	stp	q1, q0, [x12, #-16]
	sub	x12, x12, #32
	cbnz	x13, .LBB1_20
// %bb.21:
	cmp	x2, x9
	b.eq	.LBB1_28
// %bb.22:
	cbz	x10, .LBB1_26
.LBB1_23:
	mov	x11, #-8                        // =0xfffffffffffffff8
	and	x10, x2, #0xfffffffffffffff8
	and	x8, x2, #0x7
	sub	x12, x11, x9
	sub	x9, x9, x10
	add	x11, x1, x12
	add	x12, x0, x12
.LBB1_24:                               // =>This Inner Loop Header: Depth=1
	ldr	d0, [x11, x2]
	adds	x9, x9, #8
	sub	x11, x11, #8
	str	d0, [x12, x2]
	sub	x12, x12, #8
	b.ne	.LBB1_24
// %bb.25:
	cmp	x2, x10
	b.eq	.LBB1_28
.LBB1_26:
	sub	x9, x0, #1
	sub	x10, x1, #1
.LBB1_27:                               // =>This Inner Loop Header: Depth=1
	mov	x11, x8
	ldrb	w12, [x10, x8]
	subs	x8, x8, #1
	strb	w12, [x9, x11]
	b.ne	.LBB1_27
.LBB1_28:
	ret
.Lfunc_end1:
	.size	memmove, .Lfunc_end1-memmove
                                        // -- End function
	.globl	memset                          // -- Begin function memset
	.p2align	2
	.type	memset,@function
memset:                                 // @memset
// %bb.0:
	cbz	x2, .LBB2_13
// %bb.1:
	cmp	x2, #8
	b.hs	.LBB2_3
// %bb.2:
	mov	x8, x0
	mov	x9, x2
	b	.LBB2_12
.LBB2_3:
	cmp	x2, #32
	b.hs	.LBB2_5
// %bb.4:
	mov	x10, xzr
	b	.LBB2_9
.LBB2_5:
	dup	v0.16b, w1
	and	x10, x2, #0xffffffffffffffe0
	and	x11, x2, #0x18
	add	x8, x0, x10
	and	x9, x2, #0x1f
	add	x12, x0, #16
	and	x13, x2, #0xffffffffffffffe0
.LBB2_6:                                // =>This Inner Loop Header: Depth=1
	subs	x13, x13, #32
	stp	q0, q0, [x12, #-16]
	add	x12, x12, #32
	b.ne	.LBB2_6
// %bb.7:
	cmp	x2, x10
	b.eq	.LBB2_13
// %bb.8:
	cbz	x11, .LBB2_12
.LBB2_9:
	dup	v0.8b, w1
	and	x11, x2, #0xfffffffffffffff8
	and	x9, x2, #0x7
	add	x8, x0, x11
	sub	x12, x10, x11
	add	x10, x0, x10
.LBB2_10:                               // =>This Inner Loop Header: Depth=1
	adds	x12, x12, #8
	str	d0, [x10], #8
	b.ne	.LBB2_10
// %bb.11:
	cmp	x2, x11
	b.eq	.LBB2_13
.LBB2_12:                               // =>This Inner Loop Header: Depth=1
	subs	x9, x9, #1
	strb	w1, [x8], #1
	b.ne	.LBB2_12
.LBB2_13:
	ret
.Lfunc_end2:
	.size	memset, .Lfunc_end2-memset
                                        // -- End function
	.globl	memcmp                          // -- Begin function memcmp
	.p2align	2
	.type	memcmp,@function
memcmp:                                 // @memcmp
// %bb.0:
	cbz	x2, .LBB3_3
.LBB3_1:                                // =>This Inner Loop Header: Depth=1
	ldrb	w8, [x0], #1
	ldrb	w9, [x1], #1
	subs	w8, w8, w9
	b.ne	.LBB3_4
// %bb.2:                               //   in Loop: Header=BB3_1 Depth=1
	subs	x2, x2, #1
	b.ne	.LBB3_1
.LBB3_3:
	mov	w8, wzr
.LBB3_4:
	mov	w0, w8
	ret
.Lfunc_end3:
	.size	memcmp, .Lfunc_end3-memcmp
                                        // -- End function
	.globl	strlen                          // -- Begin function strlen
	.p2align	2
	.type	strlen,@function
strlen:                                 // @strlen
// %bb.0:
	mov	x8, xzr
.LBB4_1:                                // =>This Inner Loop Header: Depth=1
	ldrb	w9, [x0, x8]
	add	x8, x8, #1
	cbnz	w9, .LBB4_1
// %bb.2:
	sub	x0, x8, #1
	ret
.Lfunc_end4:
	.size	strlen, .Lfunc_end4-strlen
                                        // -- End function
	.globl	sqrt                            // -- Begin function sqrt
	.p2align	2
	.type	sqrt,@function
sqrt:                                   // @sqrt
// %bb.0:
	//APP
	fsqrt	d0, d0
	//NO_APP
	ret
.Lfunc_end5:
	.size	sqrt, .Lfunc_end5-sqrt
                                        // -- End function
	.globl	sqrtf                           // -- Begin function sqrtf
	.p2align	2
	.type	sqrtf,@function
sqrtf:                                  // @sqrtf
// %bb.0:
	//APP
	fsqrt	s0, s0
	//NO_APP
	ret
.Lfunc_end6:
	.size	sqrtf, .Lfunc_end6-sqrtf
                                        // -- End function
	.globl	lrint                           // -- Begin function lrint
	.p2align	2
	.type	lrint,@function
lrint:                                  // @lrint
// %bb.0:
	//APP
	frintx	d0, d0
	fcvtzs	x0, d0
	//NO_APP
	ret
.Lfunc_end7:
	.size	lrint, .Lfunc_end7-lrint
                                        // -- End function
	.globl	lrintf                          // -- Begin function lrintf
	.p2align	2
	.type	lrintf,@function
lrintf:                                 // @lrintf
// %bb.0:
	//APP
	frintx	s0, s0
	fcvtzs	x0, s0
	//NO_APP
	ret
.Lfunc_end8:
	.size	lrintf, .Lfunc_end8-lrintf
                                        // -- End function
	.globl	__udivti3                       // -- Begin function __udivti3
	.p2align	2
	.type	__udivti3,@function
__udivti3:                              // @__udivti3
// %bb.0:
	sub	sp, sp, #32
	mov	x4, sp
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	bl	divide
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #32
	ret
.Lfunc_end9:
	.size	__udivti3, .Lfunc_end9-__udivti3
                                        // -- End function
	.p2align	2                               // -- Begin function divide
	.type	divide,@function
divide:                                 // @divide
// %bb.0:
	mov	x10, xzr
	mov	x9, xzr
	mov	w8, #128                        // =0x80
.LBB10_1:                               // =>This Inner Loop Header: Depth=1
	extr	x11, x10, x1, #63
	extr	x9, x9, x10, #63
	extr	x1, x1, x0, #63
	cmp	x11, x2
	sbcs	xzr, x9, x3
	cset	w12, hs
	tst	w12, #0x1
	orr	x0, x12, x0, lsl #1
	csel	x10, x2, xzr, ne
	csel	x13, x3, xzr, ne
	subs	x10, x11, x10
	sbc	x9, x9, x13
	subs	w8, w8, #1
	b.ne	.LBB10_1
// %bb.2:
	stp	x10, x9, [x4]
	ret
.Lfunc_end10:
	.size	divide, .Lfunc_end10-divide
                                        // -- End function
	.globl	__umodti3                       // -- Begin function __umodti3
	.p2align	2
	.type	__umodti3,@function
__umodti3:                              // @__umodti3
// %bb.0:
	sub	sp, sp, #32
	mov	x4, sp
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	bl	divide
	ldp	x0, x1, [sp]
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #32
	ret
.Lfunc_end11:
	.size	__umodti3, .Lfunc_end11-__umodti3
                                        // -- End function
	.globl	__divti3                        // -- Begin function __divti3
	.p2align	2
	.type	__divti3,@function
__divti3:                               // @__divti3
// %bb.0:
	sub	sp, sp, #48
	asr	x8, x1, #63
	asr	x9, x3, #63
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	x20, x1
	mov	x19, x3
	mov	x4, sp
	eor	x10, x0, x8
	eor	x11, x1, x8
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	subs	x0, x10, x8
	eor	x10, x2, x9
	add	x29, sp, #16
	sbc	x1, x11, x8
	eor	x8, x3, x9
	subs	x2, x10, x9
	sbc	x3, x8, x9
	bl	divide
	lsr	x8, x20, #63
	lsr	x9, x19, #63
	negs	x10, x0
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ngc	x11, x1
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	cmp	w8, w9
	csel	x0, x0, x10, eq
	csel	x1, x1, x11, eq
	add	sp, sp, #48
	ret
.Lfunc_end12:
	.size	__divti3, .Lfunc_end12-__divti3
                                        // -- End function
	.globl	__modti3                        // -- Begin function __modti3
	.p2align	2
	.type	__modti3,@function
__modti3:                               // @__modti3
// %bb.0:
	sub	sp, sp, #48
	asr	x8, x1, #63
	asr	x9, x3, #63
	str	x19, [sp, #32]                  // 8-byte Spill
	mov	x19, x1
	mov	x4, sp
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	eor	x10, x0, x8
	eor	x11, x1, x8
	add	x29, sp, #16
	subs	x0, x10, x8
	eor	x10, x2, x9
	sbc	x1, x11, x8
	eor	x8, x3, x9
	subs	x2, x10, x9
	sbc	x3, x8, x9
	bl	divide
	ldp	x8, x9, [sp]
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	negs	x10, x8
	ngc	x11, x9
	cmp	x19, #0
	ldr	x19, [sp, #32]                  // 8-byte Reload
	csel	x0, x10, x8, mi
	csel	x1, x11, x9, mi
	add	sp, sp, #48
	ret
.Lfunc_end13:
	.size	__modti3, .Lfunc_end13-__modti3
                                        // -- End function
	.globl	__floatuntidf                   // -- Begin function __floatuntidf
	.p2align	2
	.type	__floatuntidf,@function
__floatuntidf:                          // @__floatuntidf
// %bb.0:
	ucvtf	d0, x1
	ucvtf	d1, x0
	mov	x8, #4895412794951729152        // =0x43f0000000000000
	fmov	d2, x8
	fmadd	d0, d0, d2, d1
	ret
.Lfunc_end14:
	.size	__floatuntidf, .Lfunc_end14-__floatuntidf
                                        // -- End function
	.globl	__floattidf                     // -- Begin function __floattidf
	.p2align	2
	.type	__floattidf,@function
__floattidf:                            // @__floattidf
// %bb.0:
	tbnz	x1, #63, .LBB15_2
// %bb.1:
	ucvtf	d0, x1
	ucvtf	d1, x0
	mov	x8, #4895412794951729152        // =0x43f0000000000000
	fmov	d2, x8
	fmadd	d0, d0, d2, d1
	ret
.LBB15_2:
	negs	x8, x0
	ngc	x9, x1
	ucvtf	d1, x8
	mov	x8, #4895412794951729152        // =0x43f0000000000000
	ucvtf	d0, x9
	fmov	d2, x8
	fnmadd	d0, d0, d2, d1
	ret
.Lfunc_end15:
	.size	__floattidf, .Lfunc_end15-__floattidf
                                        // -- End function
	.globl	__floatuntisf                   // -- Begin function __floatuntisf
	.p2align	2
	.type	__floatuntisf,@function
__floatuntisf:                          // @__floatuntisf
// %bb.0:
	ucvtf	d0, x1
	ucvtf	d1, x0
	mov	x8, #4895412794951729152        // =0x43f0000000000000
	fmov	d2, x8
	fmadd	d0, d0, d2, d1
	fcvt	s0, d0
	ret
.Lfunc_end16:
	.size	__floatuntisf, .Lfunc_end16-__floatuntisf
                                        // -- End function
	.globl	__floattisf                     // -- Begin function __floattisf
	.p2align	2
	.type	__floattisf,@function
__floattisf:                            // @__floattisf
// %bb.0:
	negs	x8, x0
	ucvtf	d0, x0
	ucvtf	d1, x1
	ngc	x9, x1
	ucvtf	d3, x8
	mov	x8, #4895412794951729152        // =0x43f0000000000000
	ucvtf	d2, x9
	mov	x9, #4895412794951729152        // =0x43f0000000000000
	fmov	d4, x8
	fmov	d5, x9
	tst	x1, #0x8000000000000000
	fmadd	d0, d1, d4, d0
	fnmadd	d1, d2, d5, d3
	fcsel	d0, d0, d1, eq
	fcvt	s0, d0
	ret
.Lfunc_end17:
	.size	__floattisf, .Lfunc_end17-__floattisf
                                        // -- End function
	.globl	__fixunsdfti                    // -- Begin function __fixunsdfti
	.p2align	2
	.type	__fixunsdfti,@function
__fixunsdfti:                           // @__fixunsdfti
// %bb.0:
	mov	x8, #4318952042648305664        // =0x3bf0000000000000
	fmov	d1, x8
	mov	x8, #4895412794951729152        // =0x43f0000000000000
	fmul	d1, d0, d1
	fcvtzu	x9, d1
	fmov	d1, x8
	fcmp	d0, d1
	csel	x1, x9, xzr, ge
	ucvtf	d2, x1
	fmsub	d0, d2, d1, d0
	fcvtzu	x0, d0
	ret
.Lfunc_end18:
	.size	__fixunsdfti, .Lfunc_end18-__fixunsdfti
                                        // -- End function
	.globl	__fixdfti                       // -- Begin function __fixdfti
	.p2align	2
	.type	__fixdfti,@function
__fixdfti:                              // @__fixdfti
// %bb.0:
	mov	x8, #4318952042648305664        // =0x3bf0000000000000
	fmov	d1, x8
	mov	x8, #-4904419994206470144       // =0xbbf0000000000000
	fmov	d2, x8
	mov	x8, #4895412794951729152        // =0x43f0000000000000
	fmul	d1, d0, d1
	fmul	d2, d0, d2
	fcvtzu	x9, d1
	fmov	d1, x8
	mov	x8, #-4327959241903046656       // =0xc3f0000000000000
	fcvtzu	x10, d2
	fmov	d2, x8
	fcmp	d0, d1
	csel	x8, x9, xzr, ge
	fcmp	d0, d2
	csel	x9, x10, xzr, ls
	ucvtf	d3, x9
	fnmsub	d2, d3, d2, d0
	ucvtf	d3, x8
	fmsub	d1, d3, d1, d0
	fcvtzu	x10, d2
	fcvtzu	x11, d1
	negs	x10, x10
	ngc	x9, x9
	fcmp	d0, #0.0
	csel	x0, x11, x10, pl
	csel	x1, x8, x9, pl
	ret
.Lfunc_end19:
	.size	__fixdfti, .Lfunc_end19-__fixdfti
                                        // -- End function
	.globl	__fixunssfti                    // -- Begin function __fixunssfti
	.p2align	2
	.type	__fixunssfti,@function
__fixunssfti:                           // @__fixunssfti
// %bb.0:
	fcvt	d1, s0
	mov	x8, #4318952042648305664        // =0x3bf0000000000000
	fmov	d2, x8
	mov	w8, #1602224128                 // =0x5f800000
	fmul	d2, d1, d2
	fcvtzu	x9, d2
	fmov	s2, w8
	mov	x8, #-4327959241903046656       // =0xc3f0000000000000
	fcmp	s0, s2
	fmov	d2, x8
	csel	x1, x9, xzr, ge
	ucvtf	d0, x1
	fmadd	d0, d0, d2, d1
	fcvtzu	x0, d0
	ret
.Lfunc_end20:
	.size	__fixunssfti, .Lfunc_end20-__fixunssfti
                                        // -- End function
	.globl	__fixsfti                       // -- Begin function __fixsfti
	.p2align	2
	.type	__fixsfti,@function
__fixsfti:                              // @__fixsfti
// %bb.0:
	fcvt	d1, s0
	mov	x8, #4318952042648305664        // =0x3bf0000000000000
	fmov	d2, x8
	mov	x8, #-4904419994206470144       // =0xbbf0000000000000
	fmov	d3, x8
	mov	w8, #1602224128                 // =0x5f800000
	fmul	d2, d1, d2
	fmul	d3, d1, d3
	fcvtzu	x9, d2
	fmov	s2, w8
	mov	w8, #-545259520                 // =0xdf800000
	fcvtzu	x10, d3
	fcmp	s0, s2
	fmov	s2, w8
	csel	x8, x9, xzr, ge
	fcmp	s0, s2
	ucvtf	d4, x8
	csel	x9, x10, xzr, ls
	mov	x10, #-4327959241903046656      // =0xc3f0000000000000
	ucvtf	d2, x9
	fmov	d3, x10
	fnmsub	d2, d2, d3, d1
	fmadd	d1, d4, d3, d1
	fcvtzu	x10, d2
	fcvtzu	x11, d1
	negs	x10, x10
	ngc	x9, x9
	fcmp	s0, #0.0
	csel	x0, x11, x10, pl
	csel	x1, x8, x9, pl
	ret
.Lfunc_end21:
	.size	__fixsfti, .Lfunc_end21-__fixsfti
                                        // -- End function
	.globl	main                            // -- Begin function main
	.p2align	2
	.type	main,@function
main:                                   // @main
// %bb.0:
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x9, #8997                       // =0x2325
	adrp	x8, h
	mov	x29, sp
	movk	x9, #33826, lsl #16
	movk	x9, #40164, lsl #32
	movk	x9, #52210, lsl #48
	str	x9, [x8, :lo12:h]
	bl	p31_main
	mov	w0, wzr
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.Lfunc_end22:
	.size	main, .Lfunc_end22-main
                                        // -- End function
	.p2align	2                               // -- Begin function p31_main
	.type	p31_main,@function
p31_main:                               // @p31_main
// %bb.0:
	sub	sp, sp, #112
	mov	w9, #2139095040                 // =0x7f800000
	stp	d9, d8, [sp, #48]               // 16-byte Folded Spill
	mov	w8, #52429                      // =0xcccd
	fmov	s8, w9
	movk	w8, #15820, lsl #16
	mov	x0, #-1                         // =0xffffffffffffffff
	fmov	s0, w8
	stp	d13, d12, [sp, #16]             // 16-byte Folded Spill
	stp	d11, d10, [sp, #32]             // 16-byte Folded Spill
	fmov	s1, s8
	stp	x29, x30, [sp, #64]             // 16-byte Folded Spill
	add	x29, sp, #64
	str	x21, [sp, #80]                  // 8-byte Spill
	stp	x20, x19, [sp, #96]             // 16-byte Folded Spill
	bl	p31_n1
	fcvt	d0, s0
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	d0, [x29, #24]
	bl	memcpy
	adrp	x20, h
	ldr	x8, [sp, #8]
	mov	x21, #435                       // =0x1b3
	ldr	x9, [x20, :lo12:h]
	movk	x21, #256, lsl #32
	movi	v1.2s, #207, lsl #24
	mov	w0, #128                        // =0x80
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	mov	w8, #1333788672                 // =0x4f800000
	fmov	s10, w8
	fmov	s0, s10
	bl	p31_n1
	fcvt	d0, s0
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	d0, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	movi	v0.2s, #207, lsl #24
	mov	w0, #65535                      // =0xffff
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	mov	w8, #1                          // =0x1
	fmov	s9, w8
	fmov	s1, s9
	bl	p31_n1
	fcvt	d0, s0
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	d0, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	movi	v0.2s, #128, lsl #24
	mov	w0, #2147483647                 // =0x7fffffff
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	mov	w8, #50979                      // =0xc723
	movk	w8, #24330, lsl #16
	fmov	s11, w8
	fmov	s1, s11
	bl	p31_n1
	fcvt	d0, s0
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	d0, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	mov	w0, #1                          // =0x1
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x1, x8, x8, lsr #31
	str	x1, [x20, :lo12:h]
	bl	line
	mov	x19, #47806                     // =0xbabe
	movi	v0.2s, #79, lsl #24
	fmov	s1, #-2.50000000
	movk	x19, #51966, lsl #16
	movk	x19, #48879, lsl #32
	movk	x19, #57005, lsl #48
	mov	x0, x19
	bl	p31_n1
	fcvt	d0, s0
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	d0, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	movi	d0, #0000000000000000
	fmov	s1, s9
	mov	w0, #65535                      // =0xffff
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	bl	p31_n1
	fcvt	d0, s0
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	d0, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	fmov	s0, #0.50000000
	fmov	s1, #0.50000000
	mov	w0, #255                        // =0xff
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	bl	p31_n1
	fcvt	d0, s0
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	d0, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	fmov	s1, s8
	fmov	s0, #2.50000000
	mov	x0, #4294967296                 // =0x100000000
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	bl	p31_n1
	fcvt	d0, s0
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	d0, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	mov	w0, #2                          // =0x2
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x1, x8, x8, lsr #31
	str	x1, [x20, :lo12:h]
	bl	line
	mov	w8, #2143289344                 // =0x7fc00000
	fmov	s0, #2.50000000
	mov	w0, #-2147483648                // =0x80000000
	fmov	s12, w8
	fmov	s1, s12
	bl	p31_n1
	fcvt	d0, s0
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	d0, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	fmov	s1, s12
	fmov	s0, #2.50000000
	mov	w0, #32767                      // =0x7fff
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	bl	p31_n1
	fcvt	d0, s0
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	d0, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	mov	x0, xzr
	eor	x8, x9, x8
	mov	w9, #1266679808                 // =0x4b800000
	mul	x8, x8, x21
	fmov	s1, w9
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	mov	w8, #53342                      // =0xd05e
	movk	w8, #20274, lsl #16
	fmov	s13, w8
	fmov	s0, s13
	bl	p31_n1
	fcvt	d0, s0
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	d0, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	movi	d0, #0000000000000000
	fmov	s1, s11
	mov	w0, #2                          // =0x2
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	bl	p31_n1
	fcvt	d0, s0
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	d0, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	mov	w0, #3                          // =0x3
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x1, x8, x8, lsr #31
	str	x1, [x20, :lo12:h]
	bl	line
	fmov	s0, s13
	mov	x0, x19
	bl	p31_n2
	mov	x19, #3221225472                // =0xc0000000
	add	x0, sp, #8
	add	x1, x29, #24
	movk	x19, #23051, lsl #32
	mov	w2, #8                          // =0x8
	movk	x19, #16870, lsl #48
	str	x19, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	fmov	s0, s13
	mov	w0, #65535                      // =0xffff
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	bl	p31_n2
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	x19, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	fmov	s0, #1.50000000
	mov	x0, #-9223372036854775808       // =0x8000000000000000
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	bl	p31_n2
	mov	x8, #4609434218613702656        // =0x3ff8000000000000
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	x8, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	fmov	s0, s12
	mov	w0, #2                          // =0x2
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	bl	p31_n2
	mov	x8, #9221120237041090560        // =0x7ff8000000000000
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	x8, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	mov	w0, #4                          // =0x4
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x1, x8, x8, lsr #31
	str	x1, [x20, :lo12:h]
	bl	line
	fmov	s0, #-1.00000000
	mov	w0, #7                          // =0x7
	bl	p31_n2
	mov	x8, #-4616189618054758400       // =0xbff0000000000000
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	x8, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	fmov	s0, s10
	mov	w0, #2147483647                 // =0x7fffffff
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	bl	p31_n2
	mov	x8, #4751297606875873280        // =0x41f0000000000000
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	x8, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	movi	d0, #0000000000000000
	mov	w0, #128                        // =0x80
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	bl	p31_n2
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	xzr, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	movi	d0, #0000000000000000
	mov	w0, #2147483647                 // =0x7fffffff
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	bl	p31_n2
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	xzr, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	mov	w0, #5                          // =0x5
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x1, x8, x8, lsr #31
	str	x1, [x20, :lo12:h]
	bl	line
	mov	w8, #53342                      // =0xd05e
	mov	x0, xzr
	movk	w8, #53042, lsl #16
	fmov	s0, w8
	bl	p31_n2
	mov	x8, #3221225472                 // =0xc0000000
	add	x0, sp, #8
	add	x1, x29, #24
	movk	x8, #23051, lsl #32
	mov	w2, #8                          // =0x8
	movk	x8, #49638, lsl #48
	str	x8, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	fmov	s0, s9
	mov	x0, #-9223372036854775808       // =0x8000000000000000
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	bl	p31_n2
	mov	x8, #3936146074321813504        // =0x36a0000000000000
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	x8, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	fmov	s0, s8
	mov	w0, #1                          // =0x1
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	bl	p31_n2
	mov	x8, #9218868437227405312        // =0x7ff0000000000000
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	x8, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	mov	w0, #128                        // =0x80
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x8, x8, x8, lsr #31
	str	x8, [x20, :lo12:h]
	mov	w8, #-8388608                   // =0xff800000
	fmov	s0, w8
	bl	p31_n2
	mov	x8, #-4503599627370496          // =0xfff0000000000000
	add	x0, sp, #8
	add	x1, x29, #24
	mov	w2, #8                          // =0x8
	str	x8, [x29, #24]
	bl	memcpy
	ldr	x8, [sp, #8]
	ldr	x9, [x20, :lo12:h]
	mov	w0, #6                          // =0x6
	eor	x8, x9, x8
	mul	x8, x8, x21
	eor	x1, x8, x8, lsr #31
	str	x1, [x20, :lo12:h]
	bl	line
	ldr	x1, [x20, :lo12:h]
	mov	w0, #99                         // =0x63
	bl	line
	ldp	x20, x19, [sp, #96]             // 16-byte Folded Reload
	ldr	x21, [sp, #80]                  // 8-byte Reload
	ldp	x29, x30, [sp, #64]             // 16-byte Folded Reload
	ldp	d9, d8, [sp, #48]               // 16-byte Folded Reload
	ldp	d11, d10, [sp, #32]             // 16-byte Folded Reload
	ldp	d13, d12, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #112
	ret
.Lfunc_end23:
	.size	p31_main, .Lfunc_end23-p31_main
                                        // -- End function
	.p2align	2                               // -- Begin function p31_n1
	.type	p31_n1,@function
p31_n1:                                 // @p31_n1
// %bb.0:
                                        // kill: def $s1 killed $s1 def $q1
	fmov	w9, s1
	mov	w8, #2                          // =0x2
	mov	x10, #9223372036854775806       // =0x7ffffffffffffffe
	mov	w11, #-16777216                 // =0xff000000
	mvni	v2.4s, #128, lsl #24
                                        // kill: def $s0 killed $s0 def $q0
	cmn	w9, #1
	csel	x8, x8, x10, gt
	cmp	w11, w9, lsl #1
	adrp	x9, h
	csel	x8, x8, xzr, eq
	fcmp	s1, s1
	ldr	x10, [x9, :lo12:h]
	bif	v0.16b, v1.16b, v2.16b
                                        // kill: def $s0 killed $s0 killed $q0
	cinc	x8, x8, vs
	add	x8, x0, x8, lsl #1
	eor	x8, x10, x8
	mov	x10, #435                       // =0x1b3
	movk	x10, #256, lsl #32
	mul	x8, x8, x10
	eor	x8, x8, x8, lsr #31
	str	x8, [x9, :lo12:h]
	ret
.Lfunc_end24:
	.size	p31_n1, .Lfunc_end24-p31_n1
                                        // -- End function
	.section	.rodata.cst8,"aM",@progbits,8
	.p2align	3, 0x0                          // -- Begin function p31_n2
.LCPI25_0:
	.xword	0x43ef399b1438a100              // double 1.8E+19
	.text
	.p2align	2
	.type	p31_n2,@function
p31_n2:                                 // @p31_n2
// %bb.0:
	fcvt	d1, s0
	adrp	x8, .LCPI25_0
	movi	d3, #0000000000000000
	ldr	d2, [x8, :lo12:.LCPI25_0]
	mov	w9, #27432                      // =0x6b28
	fcvtzu	x8, s0
	movk	w9, #20078, lsl #16
	adrp	x11, h
	fcmp	d1, d2
	fabs	s1, s0
	fmov	s2, w9
	fccmp	s0, s3, #8, mi
	csinc	x8, x8, xzr, ge
	fcmp	s1, s2
	fmov	s2, #1.00000000
	add	x8, x8, x0
	add	x8, x8, x8, lsl #1
	fcsel	s3, s1, s2, mi
	fcsel	s2, s0, s2, mi
	fcmp	s1, s0
	frintx	s3, s3
	frintx	s2, s2
	fcvtzs	x9, s3
	fcvtzs	x10, s2
	cinc	x9, x9, gt
	add	x8, x10, x8
	ldr	x10, [x11, :lo12:h]
	add	x8, x9, x8
	mov	x9, #435                        // =0x1b3
	eor	x8, x10, x8
	movk	x9, #256, lsl #32
	mul	x8, x8, x9
	eor	x8, x8, x8, lsr #31
	str	x8, [x11, :lo12:h]
	ret
.Lfunc_end25:
	.size	p31_n2, .Lfunc_end25-p31_n2
                                        // -- End function
	.p2align	2                               // -- Begin function line
	.type	line,@function
line:                                   // @line
// %bb.0:
	sub	sp, sp, #80
	adrp	x8, .L.str
	add	x8, x8, :lo12:.L.str
	and	x10, x1, #0xf
	ubfx	x11, x1, #4, #4
	ubfx	x12, x1, #8, #4
	ldrb	w10, [x8, x10]
	ubfx	x13, x1, #12, #4
	mov	w9, #10                         // =0xa
	stp	x29, x30, [sp, #64]             // 16-byte Folded Spill
	ldrb	w11, [x8, x11]
	strb	w10, [sp, #62]
	ubfx	x10, x1, #16, #4
	ldrb	w12, [x8, x12]
	ldrb	w13, [x8, x13]
	add	x29, sp, #64
	strb	w11, [sp, #61]
	ubfx	x11, x1, #20, #4
	ldrb	w10, [x8, x10]
	strb	w12, [sp, #60]
	ubfx	x12, x1, #24, #4
                                        // kill: def $w0 killed $w0 def $x0
	strb	w13, [sp, #59]
	ldrb	w11, [x8, x11]
	lsr	w13, w1, #28
	strb	w10, [sp, #58]
	ldrb	w10, [x8, x12]
	ubfx	x12, x1, #32, #4
	strb	w11, [sp, #57]
	ldrb	w11, [x8, x13]
	ubfx	x13, x1, #36, #4
	strb	w10, [sp, #56]
	ldrb	w10, [x8, x12]
	ubfx	x12, x1, #40, #4
	strb	w11, [sp, #55]
	ldrb	w11, [x8, x13]
	ubfx	x13, x1, #44, #4
	strb	w10, [sp, #54]
	ldrb	w10, [x8, x12]
	ubfx	x12, x1, #48, #4
	strb	w11, [sp, #53]
	ldrb	w11, [x8, x13]
	ubfx	x13, x1, #52, #4
	strb	w10, [sp, #52]
	ldrb	w10, [x8, x12]
	ubfx	x12, x1, #56, #4
	strb	w11, [sp, #51]
	ldrb	w11, [x8, x13]
	strb	w10, [sp, #50]
	lsr	x10, x1, #60
	mov	w1, #21                         // =0x15
	strb	w11, [sp, #49]
	ldrb	w11, [x8, x12]
	ldrb	w8, [x8, x10]
	mov	w10, #52429                     // =0xcccd
	strb	w9, [sp, #63]
	movk	w10, #52428, lsl #16
	strb	w11, [sp, #48]
	strb	w8, [sp, #47]
	mov	w8, #32                         // =0x20
	strb	w8, [sp, #46]
	mov	x8, sp
	add	x8, x8, #43
.LBB26_1:                               // =>This Inner Loop Header: Depth=1
	umull	x12, w0, w10
	mov	w11, w0
	add	x1, x1, #1
	cmp	w0, #9
	lsr	x0, x12, #35
	msub	w12, w0, w9, w11
	orr	w12, w12, #0x30
	strb	w12, [x8, #2]
	sub	x8, x8, #1
	b.hi	.LBB26_1
// %bb.2:
	mov	w9, #46                         // =0x2e
	mov	w10, #12595                     // =0x3133
	mov	x0, x8
	strb	w9, [x8, #2]
	strh	w10, [x8]
	bl	put
	ldp	x29, x30, [sp, #64]             // 16-byte Folded Reload
	add	sp, sp, #80
	ret
.Lfunc_end26:
	.size	line, .Lfunc_end26-line
                                        // -- End function
	.p2align	2                               // -- Begin function put
	.type	put,@function
put:                                    // @put
// %bb.0:
	mov	x2, x1
	mov	x1, x0
	mov	w0, #1                          // =0x1
	//APP
	mov	x8, #64                         // =0x40
	svc	#0
	//NO_APP
	ret
.Lfunc_end27:
	.size	put, .Lfunc_end27-put
                                        // -- End function
	.type	h,@object                       // @h
	.local	h
	.comm	h,8,8
	.type	.L.str,@object                  // @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"0123456789abcdef"
	.size	.L.str, 17

