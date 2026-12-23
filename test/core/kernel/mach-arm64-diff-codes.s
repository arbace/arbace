# allmach.9.c as clang 23.1.5 compiles it (the set's flags, -S), but for its .file, .ident, .note and .addrsig (doc/core/SPEC.md §47.10): a switch of -O2 (p9_sw3)
# exit: 0
# judge: cpu
# stdout: "9.1 79a117dee5284382\n9.99 79a117dee5284382\n"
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
	csel	x10, x2, xzr, hs
	cset	w12, hs
	csel	x13, x3, xzr, hs
	subs	x10, x11, x10
	orr	x0, x12, x0, lsl #1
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
	bl	p9_main
	mov	w0, wzr
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.Lfunc_end22:
	.size	main, .Lfunc_end22-main
                                        // -- End function
	.p2align	2                               // -- Begin function p9_main
	.type	p9_main,@function
p9_main:                                // @p9_main
// %bb.0:
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	adrp	x21, h
	mov	x22, #435                       // =0x1b3
	str	x23, [sp, #16]                  // 8-byte Spill
	ldr	x23, [x21, :lo12:h]
	movk	x22, #256, lsl #32
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x19, #-2                        // =0xfffffffffffffffe
	mov	x20, #-154                      // =0xffffffffffffff66
	mov	x29, sp
.LBB23_1:                               // =>This Inner Loop Header: Depth=1
	mov	x0, x19
	mov	x1, x20
	bl	p9_sw1
	eor	x8, x23, x0
	add	x20, x20, #77
	add	x19, x19, #1
	mul	x8, x8, x22
	cmp	x20, #2310
	eor	x23, x8, x8, lsr #31
	b.ne	.LBB23_1
// %bb.2:
	mov	x0, #-1                         // =0xffffffffffffffff
	mov	w1, #3                          // =0x3
	bl	p9_sw1
	eor	x8, x23, x0
	mov	x0, #1099511627776              // =0x10000000000
	mov	w1, #3                          // =0x3
	mul	x19, x8, x22
	bl	p9_sw1
	eor	x8, x0, x19, lsr #31
	mov	w0, #1000                       // =0x3e8
	mov	w1, #3                          // =0x3
	eor	x8, x8, x19
	mul	x19, x8, x22
	bl	p9_sw1
	eor	x8, x0, x19, lsr #31
	mov	x20, #-154                      // =0xffffffffffffff66
	eor	x8, x8, x19
	mov	x19, #-2                        // =0xfffffffffffffffe
	mul	x8, x8, x22
	eor	x23, x8, x8, lsr #31
.LBB23_3:                               // =>This Inner Loop Header: Depth=1
	mov	x0, x19
	mov	x1, x20
	bl	p9_sw3
	eor	x8, x23, x0
	add	x20, x20, #77
	add	x19, x19, #1
	mul	x8, x8, x22
	cmp	x20, #2310
	eor	x23, x8, x8, lsr #31
	b.ne	.LBB23_3
// %bb.4:
	mov	x0, #-1                         // =0xffffffffffffffff
	mov	w1, #3                          // =0x3
	bl	p9_sw3
	eor	x8, x23, x0
	mov	x0, #1099511627776              // =0x10000000000
	mov	w1, #3                          // =0x3
	mul	x19, x8, x22
	bl	p9_sw3
	eor	x8, x0, x19, lsr #31
	mov	w0, #1000                       // =0x3e8
	mov	w1, #3                          // =0x3
	eor	x8, x8, x19
	mul	x19, x8, x22
	bl	p9_sw3
	eor	x8, x0, x19, lsr #31
	mov	w0, #1                          // =0x1
	eor	x8, x8, x19
	mul	x8, x8, x22
	eor	x1, x8, x8, lsr #31
	str	x1, [x21, :lo12:h]
	bl	line
	ldr	x1, [x21, :lo12:h]
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	mov	w0, #99                         // =0x63
	ldr	x23, [sp, #16]                  // 8-byte Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	b	line
.Lfunc_end23:
	.size	p9_main, .Lfunc_end23-p9_main
                                        // -- End function
	.p2align	2                               // -- Begin function p9_sw1
	.type	p9_sw1,@function
p9_sw1:                                 // @p9_sw1
// %bb.0:
	and	w8, w0, #0xffff
	lsl	x9, x1, #63
	ubfiz	x12, x1, #6, #8
	cmp	w8, w1, uxth
	mov	w14, #-13                       // =0xfffffff3
	mvn	x13, x1
	cset	w10, ls
	cmp	x0, #97
	and	x11, x1, #0x3f
	b.hi	.LBB24_4
// %bb.1:
	adrp	x8, .LJTI24_0
	add	x8, x8, :lo12:.LJTI24_0
	add	x17, x14, #16
	adr	x18, .LBB24_2
	ldrb	w15, [x8, x0]
	add	x18, x18, x15, lsl #2
	mov	x16, x10
	mov	x2, x9
	mov	x15, x12
	mov	x8, x12
	br	x18
.LBB24_2:
	lsl	x16, x1, x11
	b	.LBB24_5
.LBB24_3:
	mvn	x16, x1
	b	.LBB24_5
.LBB24_4:
	add	x16, x1, #14
.LBB24_5:
	add	x8, x0, #2
	mov	x17, x16
	cmp	x8, #97
	b.hi	.LBB24_11
// %bb.6:
	adrp	x15, .LJTI24_1
	add	x15, x15, :lo12:.LJTI24_1
	mov	x2, x17
	adr	x4, .LBB24_7
	ldrb	w16, [x15, x8]
	add	x4, x4, x16, lsl #2
	mvn	x18, x1
	mov	x15, x12
	mov	x3, x9
	mov	x8, x12
	mov	x16, x12
	br	x4
.LBB24_7:
	mov	x18, x10
	b	.LBB24_13
.LBB24_8:
	mov	x15, #4294967297                // =0x100000001
	b	.LBB24_16
.LBB24_9:
	mov	x17, x12
.LBB24_10:
	lsl	x18, x17, x11
	b	.LBB24_13
.LBB24_11:
	mov	x2, x17
.LBB24_12:
	add	x18, x2, #14
.LBB24_13:
	add	x8, x0, #4
	mov	x15, x18
	cmp	x8, #97
	b.hi	.LBB24_18
// %bb.14:
	adrp	x16, .LJTI24_2
	add	x16, x16, :lo12:.LJTI24_2
	mov	x3, x15
	adr	x4, .LBB24_15
	ldrb	w17, [x16, x8]
	add	x4, x4, x17, lsl #2
	mvn	x18, x1
	mov	x8, x12
	mov	x2, x9
	mov	x16, x12
	mov	x17, x12
	br	x4
.LBB24_15:
	mov	x18, x10
	b	.LBB24_20
.LBB24_16:
	lsl	x18, x15, x11
	b	.LBB24_20
.LBB24_17:
	mov	w8, #-1                         // =0xffffffff
	b	.LBB24_23
.LBB24_18:
	mov	x3, x15
.LBB24_19:
	add	x18, x3, #14
.LBB24_20:
	add	x15, x0, #6
	mov	x8, x18
	cmp	x15, #97
	b.hi	.LBB24_25
// %bb.21:
	adrp	x16, .LJTI24_3
	add	x16, x16, :lo12:.LJTI24_3
	mov	x2, x8
	adr	x4, .LBB24_22
	ldrb	w17, [x16, x15]
	add	x4, x4, x17, lsl #2
	mvn	x15, x1
	mov	x16, x12
	mov	x3, x9
	mov	x17, x12
	mov	x18, x12
	br	x4
.LBB24_22:
	mov	x15, x10
	b	.LBB24_27
.LBB24_23:
	lsl	x15, x8, x11
	b	.LBB24_27
.LBB24_24:
	add	x16, x14, #10
	b	.LBB24_30
.LBB24_25:
	mov	x2, x8
.LBB24_26:
	add	x15, x2, #14
.LBB24_27:
	add	x8, x0, #8
	mov	x16, x15
	cmp	x8, #97
	b.hi	.LBB24_32
// %bb.28:
	adrp	x15, .LJTI24_4
	add	x15, x15, :lo12:.LJTI24_4
	mov	x3, x16
	adr	x4, .LBB24_29
	ldrb	w17, [x15, x8]
	add	x4, x4, x17, lsl #2
	mvn	x8, x1
	mov	x2, x9
	mov	x17, x12
	mov	x18, x12
	mov	x15, x12
	br	x4
.LBB24_29:
	mov	x8, x10
	b	.LBB24_34
.LBB24_30:
	lsl	x8, x16, x11
	b	.LBB24_34
.LBB24_31:
	add	x17, x14, #8
	b	.LBB24_37
.LBB24_32:
	mov	x3, x16
.LBB24_33:
	add	x8, x3, #14
.LBB24_34:
	add	x15, x0, #10
	mov	x17, x8
	cmp	x15, #97
	b.hi	.LBB24_39
// %bb.35:
	adrp	x8, .LJTI24_5
	add	x8, x8, :lo12:.LJTI24_5
	mov	x2, x17
	adr	x4, .LBB24_36
	ldrb	w16, [x8, x15]
	add	x4, x4, x16, lsl #2
	mvn	x8, x1
	mov	x18, x12
	mov	x3, x9
	mov	x15, x12
	mov	x16, x12
	br	x4
.LBB24_36:
	mov	x8, x10
	b	.LBB24_41
.LBB24_37:
	lsl	x8, x17, x11
	b	.LBB24_41
.LBB24_38:
	add	x18, x14, #6
	b	.LBB24_44
.LBB24_39:
	mov	x2, x17
.LBB24_40:
	add	x8, x2, #14
.LBB24_41:
	add	x15, x0, #12
	mov	x18, x8
	cmp	x15, #97
	b.hi	.LBB24_46
// %bb.42:
	adrp	x8, .LJTI24_6
	add	x8, x8, :lo12:.LJTI24_6
	mov	x3, x18
	adr	x17, .LBB24_43
	ldrb	w16, [x8, x15]
	add	x17, x17, x16, lsl #2
	mvn	x8, x1
	mov	x15, x12
	mov	x2, x9
	mov	x16, x12
	br	x17
.LBB24_43:
	mov	x8, x10
	b	.LBB24_48
.LBB24_44:
	lsl	x8, x18, x11
	b	.LBB24_48
.LBB24_45:
	add	x15, x14, #4
	b	.LBB24_51
.LBB24_46:
	mov	x3, x18
.LBB24_47:
	add	x8, x3, #14
.LBB24_48:
	add	x16, x0, #14
	mov	x15, x8
	cmp	x16, #97
	b.hi	.LBB24_53
// %bb.49:
	adrp	x17, .LJTI24_7
	add	x17, x17, :lo12:.LJTI24_7
	mov	w8, #7                          // =0x7
	adr	x3, .LBB24_50
	ldrb	w18, [x17, x16]
	add	x3, x3, x18, lsl #2
	mov	x2, x15
	mvn	x17, x1
	mov	x16, x12
	mov	x18, x9
	br	x3
.LBB24_50:
	mov	x17, x10
	b	.LBB24_55
.LBB24_51:
	lsl	x17, x15, x11
	b	.LBB24_55
.LBB24_52:
	add	x16, x14, #2
	b	.LBB24_58
.LBB24_53:
	mov	x2, x15
.LBB24_54:
	add	x17, x2, #14
.LBB24_55:
	add	x8, x0, #16
	mov	x16, x17
	cmp	x8, #97
	b.hi	.LBB24_67
// %bb.56:
	adrp	x14, .LJTI24_8
	add	x14, x14, :lo12:.LJTI24_8
	mov	x18, x16
	adr	x15, .LBB24_57
	ldrb	w17, [x14, x8]
	add	x15, x15, x17, lsl #2
	mov	w8, #7                          // =0x7
	br	x15
.LBB24_57:
	mov	x0, x10
	ret
.LBB24_58:
	lsl	x0, x16, x11
	ret
.LBB24_59:
	mov	x0, x12
	ret
.LBB24_60:
	mov	x0, x13
	ret
.LBB24_61:
	mov	w8, #-13                        // =0xfffffff3
	mov	x0, x8
	ret
.LBB24_62:
	mov	x8, #-3689348814741910324       // =0xcccccccccccccccc
	movk	x8, #52429
	umulh	x8, x16, x8
	lsr	x0, x8, #3
	ret
.LBB24_63:
	mov	w8, #16                         // =0x10
.LBB24_64:
	mov	x0, x8
	ret
.LBB24_65:
	sxth	x0, w1
	ret
.LBB24_66:
	mov	x0, x9
	ret
.LBB24_67:
	mov	x18, x16
.LBB24_68:
	add	x0, x18, #14
	ret
.Lfunc_end24:
	.size	p9_sw1, .Lfunc_end24-p9_sw1
	.section	.rodata,"a",@progbits
.LJTI24_0:
	.byte	(.LBB24_23-.LBB24_2)>>2
	.byte	(.LBB24_8-.LBB24_2)>>2
	.byte	(.LBB24_16-.LBB24_2)>>2
	.byte	(.LBB24_10-.LBB24_2)>>2
	.byte	(.LBB24_9-.LBB24_2)>>2
	.byte	(.LBB24_2-.LBB24_2)>>2
	.byte	(.LBB24_2-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_7-.LBB24_2)>>2
	.byte	(.LBB24_5-.LBB24_2)>>2
	.byte	(.LBB24_5-.LBB24_2)>>2
	.byte	(.LBB24_5-.LBB24_2)>>2
	.byte	(.LBB24_5-.LBB24_2)>>2
	.byte	(.LBB24_3-.LBB24_2)>>2
	.byte	(.LBB24_3-.LBB24_2)>>2
	.byte	(.LBB24_12-.LBB24_2)>>2
.LJTI24_1:
	.byte	(.LBB24_30-.LBB24_7)>>2
	.byte	(.LBB24_17-.LBB24_7)>>2
	.byte	(.LBB24_23-.LBB24_7)>>2
	.byte	(.LBB24_8-.LBB24_7)>>2
	.byte	(.LBB24_16-.LBB24_7)>>2
	.byte	(.LBB24_10-.LBB24_7)>>2
	.byte	(.LBB24_10-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_12-.LBB24_7)>>2
	.byte	(.LBB24_15-.LBB24_7)>>2
	.byte	(.LBB24_7-.LBB24_7)>>2
	.byte	(.LBB24_7-.LBB24_7)>>2
	.byte	(.LBB24_7-.LBB24_7)>>2
	.byte	(.LBB24_7-.LBB24_7)>>2
	.byte	(.LBB24_13-.LBB24_7)>>2
	.byte	(.LBB24_13-.LBB24_7)>>2
	.byte	(.LBB24_19-.LBB24_7)>>2
.LJTI24_2:
	.byte	(.LBB24_37-.LBB24_15)>>2
	.byte	(.LBB24_24-.LBB24_15)>>2
	.byte	(.LBB24_30-.LBB24_15)>>2
	.byte	(.LBB24_17-.LBB24_15)>>2
	.byte	(.LBB24_23-.LBB24_15)>>2
	.byte	(.LBB24_16-.LBB24_15)>>2
	.byte	(.LBB24_16-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_19-.LBB24_15)>>2
	.byte	(.LBB24_22-.LBB24_15)>>2
	.byte	(.LBB24_15-.LBB24_15)>>2
	.byte	(.LBB24_15-.LBB24_15)>>2
	.byte	(.LBB24_15-.LBB24_15)>>2
	.byte	(.LBB24_15-.LBB24_15)>>2
	.byte	(.LBB24_20-.LBB24_15)>>2
	.byte	(.LBB24_20-.LBB24_15)>>2
	.byte	(.LBB24_26-.LBB24_15)>>2
.LJTI24_3:
	.byte	(.LBB24_44-.LBB24_22)>>2
	.byte	(.LBB24_31-.LBB24_22)>>2
	.byte	(.LBB24_37-.LBB24_22)>>2
	.byte	(.LBB24_24-.LBB24_22)>>2
	.byte	(.LBB24_30-.LBB24_22)>>2
	.byte	(.LBB24_23-.LBB24_22)>>2
	.byte	(.LBB24_23-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_26-.LBB24_22)>>2
	.byte	(.LBB24_29-.LBB24_22)>>2
	.byte	(.LBB24_22-.LBB24_22)>>2
	.byte	(.LBB24_22-.LBB24_22)>>2
	.byte	(.LBB24_22-.LBB24_22)>>2
	.byte	(.LBB24_22-.LBB24_22)>>2
	.byte	(.LBB24_27-.LBB24_22)>>2
	.byte	(.LBB24_27-.LBB24_22)>>2
	.byte	(.LBB24_33-.LBB24_22)>>2
.LJTI24_4:
	.byte	(.LBB24_51-.LBB24_29)>>2
	.byte	(.LBB24_38-.LBB24_29)>>2
	.byte	(.LBB24_44-.LBB24_29)>>2
	.byte	(.LBB24_31-.LBB24_29)>>2
	.byte	(.LBB24_37-.LBB24_29)>>2
	.byte	(.LBB24_30-.LBB24_29)>>2
	.byte	(.LBB24_30-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_33-.LBB24_29)>>2
	.byte	(.LBB24_36-.LBB24_29)>>2
	.byte	(.LBB24_29-.LBB24_29)>>2
	.byte	(.LBB24_29-.LBB24_29)>>2
	.byte	(.LBB24_29-.LBB24_29)>>2
	.byte	(.LBB24_29-.LBB24_29)>>2
	.byte	(.LBB24_34-.LBB24_29)>>2
	.byte	(.LBB24_34-.LBB24_29)>>2
	.byte	(.LBB24_40-.LBB24_29)>>2
.LJTI24_5:
	.byte	(.LBB24_58-.LBB24_36)>>2
	.byte	(.LBB24_45-.LBB24_36)>>2
	.byte	(.LBB24_51-.LBB24_36)>>2
	.byte	(.LBB24_38-.LBB24_36)>>2
	.byte	(.LBB24_44-.LBB24_36)>>2
	.byte	(.LBB24_37-.LBB24_36)>>2
	.byte	(.LBB24_37-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_40-.LBB24_36)>>2
	.byte	(.LBB24_43-.LBB24_36)>>2
	.byte	(.LBB24_36-.LBB24_36)>>2
	.byte	(.LBB24_36-.LBB24_36)>>2
	.byte	(.LBB24_36-.LBB24_36)>>2
	.byte	(.LBB24_36-.LBB24_36)>>2
	.byte	(.LBB24_41-.LBB24_36)>>2
	.byte	(.LBB24_41-.LBB24_36)>>2
	.byte	(.LBB24_47-.LBB24_36)>>2
.LJTI24_6:
	.byte	(.LBB24_59-.LBB24_43)>>2
	.byte	(.LBB24_52-.LBB24_43)>>2
	.byte	(.LBB24_58-.LBB24_43)>>2
	.byte	(.LBB24_45-.LBB24_43)>>2
	.byte	(.LBB24_51-.LBB24_43)>>2
	.byte	(.LBB24_44-.LBB24_43)>>2
	.byte	(.LBB24_44-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_47-.LBB24_43)>>2
	.byte	(.LBB24_50-.LBB24_43)>>2
	.byte	(.LBB24_43-.LBB24_43)>>2
	.byte	(.LBB24_43-.LBB24_43)>>2
	.byte	(.LBB24_43-.LBB24_43)>>2
	.byte	(.LBB24_43-.LBB24_43)>>2
	.byte	(.LBB24_48-.LBB24_43)>>2
	.byte	(.LBB24_48-.LBB24_43)>>2
	.byte	(.LBB24_54-.LBB24_43)>>2
.LJTI24_7:
	.byte	(.LBB24_64-.LBB24_50)>>2
	.byte	(.LBB24_61-.LBB24_50)>>2
	.byte	(.LBB24_59-.LBB24_50)>>2
	.byte	(.LBB24_52-.LBB24_50)>>2
	.byte	(.LBB24_58-.LBB24_50)>>2
	.byte	(.LBB24_51-.LBB24_50)>>2
	.byte	(.LBB24_51-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_54-.LBB24_50)>>2
	.byte	(.LBB24_57-.LBB24_50)>>2
	.byte	(.LBB24_50-.LBB24_50)>>2
	.byte	(.LBB24_50-.LBB24_50)>>2
	.byte	(.LBB24_50-.LBB24_50)>>2
	.byte	(.LBB24_50-.LBB24_50)>>2
	.byte	(.LBB24_55-.LBB24_50)>>2
	.byte	(.LBB24_55-.LBB24_50)>>2
	.byte	(.LBB24_68-.LBB24_50)>>2
.LJTI24_8:
	.byte	(.LBB24_63-.LBB24_57)>>2
	.byte	(.LBB24_62-.LBB24_57)>>2
	.byte	(.LBB24_64-.LBB24_57)>>2
	.byte	(.LBB24_61-.LBB24_57)>>2
	.byte	(.LBB24_59-.LBB24_57)>>2
	.byte	(.LBB24_58-.LBB24_57)>>2
	.byte	(.LBB24_58-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_68-.LBB24_57)>>2
	.byte	(.LBB24_65-.LBB24_57)>>2
	.byte	(.LBB24_57-.LBB24_57)>>2
	.byte	(.LBB24_57-.LBB24_57)>>2
	.byte	(.LBB24_57-.LBB24_57)>>2
	.byte	(.LBB24_57-.LBB24_57)>>2
	.byte	(.LBB24_60-.LBB24_57)>>2
	.byte	(.LBB24_60-.LBB24_57)>>2
	.byte	(.LBB24_66-.LBB24_57)>>2
                                        // -- End function
	.text
	.p2align	2                               // -- Begin function p9_sw3
	.type	p9_sw3,@function
p9_sw3:                                 // @p9_sw3
// %bb.0:
	sxtb	w10, w0
	ubfx	x11, x0, #8, #8
	sxtw	x13, w0
	mov	w9, #9                          // =0x9
	and	w12, w0, #0xffff
	adrp	x14, .LJTI25_0
	add	x14, x14, :lo12:.LJTI25_0
	mov	w15, #127                       // =0x7f
	mov	w16, w10
	mov	x8, x1
	b	.LBB25_3
.LBB25_1:                               //   in Loop: Header=BB25_3 Depth=1
	sxtw	x8, w17
.LBB25_2:                               //   in Loop: Header=BB25_3 Depth=1
	subs	w9, w9, #1
	add	w16, w16, #4
	b.eq	.LBB25_16
.LBB25_3:                               // =>This Inner Loop Header: Depth=1
	and	w17, w16, #0xff
	sub	w18, w17, #1
	mov	x17, x8
	cmp	w18, #113
	b.hi	.LBB25_12
// %bb.4:                               //   in Loop: Header=BB25_3 Depth=1
	adr	x2, .LBB25_1
	ldrb	w8, [x14, x18]
	add	x2, x2, x8, lsl #2
	mov	w8, #112                        // =0x70
	br	x2
.LBB25_5:                               //   in Loop: Header=BB25_3 Depth=1
	mov	x8, x0
	b	.LBB25_2
.LBB25_6:                               //   in Loop: Header=BB25_3 Depth=1
	mov	x8, x11
	b	.LBB25_2
.LBB25_7:                               //   in Loop: Header=BB25_3 Depth=1
	mov	x8, x1
	b	.LBB25_2
.LBB25_8:                               //   in Loop: Header=BB25_3 Depth=1
	lsr	x8, x15, x17
	b	.LBB25_2
.LBB25_9:                               //   in Loop: Header=BB25_3 Depth=1
	mov	x8, x13
	b	.LBB25_2
.LBB25_10:                              //   in Loop: Header=BB25_3 Depth=1
	cmp	w12, w17, uxth
	cset	w8, hs
	b	.LBB25_2
.LBB25_11:                              //   in Loop: Header=BB25_3 Depth=1
	cmp	w10, w17, sxtb
	cset	w8, le
	b	.LBB25_2
.LBB25_12:                              //   in Loop: Header=BB25_3 Depth=1
	add	x8, x17, #87
	b	.LBB25_2
.LBB25_13:                              //   in Loop: Header=BB25_3 Depth=1
	sub	x8, x0, x1
	b	.LBB25_2
.LBB25_14:                              //   in Loop: Header=BB25_3 Depth=1
	orr	x8, x17, #0x1
	udiv	x17, x1, x8
	msub	x8, x17, x8, x1
	b	.LBB25_2
.LBB25_15:                              //   in Loop: Header=BB25_3 Depth=1
	tst	x17, #0xffff
	cset	w8, ne
	b	.LBB25_2
.LBB25_16:
	mov	x0, x8
	ret
.Lfunc_end25:
	.size	p9_sw3, .Lfunc_end25-p9_sw3
	.section	.rodata,"a",@progbits
.LJTI25_0:
	.byte	(.LBB25_2-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_2-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_2-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_11-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_5-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_5-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_9-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_10-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_13-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_6-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_6-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_1-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_1-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_8-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_7-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_7-.LBB25_1)>>2
	.byte	(.LBB25_15-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_12-.LBB25_1)>>2
	.byte	(.LBB25_14-.LBB25_1)>>2
                                        // -- End function
	.text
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
	mov	w1, #20                         // =0x14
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
	add	x8, x8, #44
.LBB26_1:                               // =>This Inner Loop Header: Depth=1
	umull	x12, w0, w10
	mov	w11, w0
	add	x1, x1, #1
	cmp	w11, #9
	lsr	x0, x12, #35
	msub	w12, w0, w9, w11
	orr	w12, w12, #0x30
	strb	w12, [x8, #1]
	sub	x8, x8, #1
	b.hi	.LBB26_1
// %bb.2:
	mov	w9, #11833                      // =0x2e39
	mov	x0, x8
	strh	w9, [x8]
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

