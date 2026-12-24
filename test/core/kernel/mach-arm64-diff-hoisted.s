# allmach.1.c as clang 23.1.5 compiles it (the set's flags, -S), but for its .file, .ident, .note and .addrsig (doc/core/SPEC.md §47.10): the switch whose table's adr clang hoists out of its loop (p1_sw1, -O1)
# exit: 0
# judge: cpu
# stdout: "1.1 917adfd7db33400a\n1.99 840bfa311dbff453\n"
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
	cbz	x2, .LBB0_3
// %bb.1:
	mov	x8, x0
.LBB0_2:                                // =>This Inner Loop Header: Depth=1
	ldrb	w9, [x1], #1
	subs	x2, x2, #1
	strb	w9, [x8], #1
	b.ne	.LBB0_2
.LBB0_3:
	ret
.Lfunc_end0:
	.size	memcpy, .Lfunc_end0-memcpy
                                        // -- End function
	.globl	memmove                         // -- Begin function memmove
	.p2align	2
	.type	memmove,@function
memmove:                                // @memmove
// %bb.0:
	cmp	x0, x1
	b.hs	.LBB1_4
// %bb.1:
	cbz	x2, .LBB1_7
// %bb.2:
	mov	x8, x0
.LBB1_3:                                // =>This Inner Loop Header: Depth=1
	ldrb	w9, [x1], #1
	subs	x2, x2, #1
	strb	w9, [x8], #1
	b.ne	.LBB1_3
	b	.LBB1_7
.LBB1_4:
	cbz	x2, .LBB1_7
// %bb.5:
	sub	x8, x0, #1
	sub	x9, x1, #1
.LBB1_6:                                // =>This Inner Loop Header: Depth=1
	mov	x10, x2
	ldrb	w11, [x9, x2]
	subs	x2, x2, #1
	strb	w11, [x8, x10]
	b.ne	.LBB1_6
.LBB1_7:
	ret
.Lfunc_end1:
	.size	memmove, .Lfunc_end1-memmove
                                        // -- End function
	.globl	memset                          // -- Begin function memset
	.p2align	2
	.type	memset,@function
memset:                                 // @memset
// %bb.0:
	cbz	x2, .LBB2_3
// %bb.1:
	mov	x8, x0
.LBB2_2:                                // =>This Inner Loop Header: Depth=1
	subs	x2, x2, #1
	strb	w1, [x8], #1
	b.ne	.LBB2_2
.LBB2_3:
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
	bl	p1_main
	mov	w0, wzr
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.Lfunc_end22:
	.size	main, .Lfunc_end22-main
                                        // -- End function
	.p2align	2                               // -- Begin function p1_main
	.type	p1_main,@function
p1_main:                                // @p1_main
// %bb.0:
	stp	x29, x30, [sp, #-64]!           // 16-byte Folded Spill
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	adrp	x21, h
	mov	x22, #435                       // =0x1b3
	str	x23, [sp, #16]                  // 8-byte Spill
	ldr	x23, [x21, :lo12:h]
	movk	x22, #256, lsl #32
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	x19, #-122                      // =0xffffffffffffff86
	mov	x20, #-9394                     // =0xffffffffffffdb4e
	mov	x29, sp
.LBB23_1:                               // =>This Inner Loop Header: Depth=1
	mov	x0, x19
	mov	x1, x20
	bl	p1_sw1
	eor	x8, x23, x0
	add	x19, x19, #1
	add	x20, x20, #77
	mul	x8, x8, x22
	cmn	x19, #90
	eor	x23, x8, x8, lsr #31
	str	x23, [x21, :lo12:h]
	b.ne	.LBB23_1
// %bb.2:
	mov	x0, #-1                         // =0xffffffffffffffff
	mov	w1, #3                          // =0x3
	bl	p1_sw1
	ldr	x8, [x21, :lo12:h]
	mov	w1, #3                          // =0x3
	eor	x8, x8, x0
	mov	x0, #1099511627776              // =0x10000000000
	mul	x19, x8, x22
	bl	p1_sw1
	eor	x8, x0, x19, lsr #31
	mov	w0, #1000                       // =0x3e8
	mov	w1, #3                          // =0x3
	eor	x8, x8, x19
	mul	x20, x8, x22
	bl	p1_sw1
	eor	x8, x0, x20, lsr #31
	mov	x19, #-2                        // =0xfffffffffffffffe
	eor	x8, x8, x20
	mov	x20, #-154                      // =0xffffffffffffff66
	mul	x8, x8, x22
	eor	x23, x8, x8, lsr #31
	str	x23, [x21, :lo12:h]
.LBB23_3:                               // =>This Inner Loop Header: Depth=1
	mov	x0, x19
	mov	x1, x20
	bl	p1_sw3
	eor	x8, x23, x0
	add	x20, x20, #77
	add	x19, x19, #1
	mul	x8, x8, x22
	cmp	x20, #2310
	eor	x23, x8, x8, lsr #31
	str	x23, [x21, :lo12:h]
	b.ne	.LBB23_3
// %bb.4:
	mov	x0, #-1                         // =0xffffffffffffffff
	mov	w1, #3                          // =0x3
	bl	p1_sw3
	ldr	x8, [x21, :lo12:h]
	mov	w1, #3                          // =0x3
	eor	x8, x8, x0
	mov	x0, #1099511627776              // =0x10000000000
	mul	x19, x8, x22
	bl	p1_sw3
	eor	x8, x0, x19, lsr #31
	mov	w0, #1000                       // =0x3e8
	mov	w1, #3                          // =0x3
	eor	x8, x8, x19
	mul	x19, x8, x22
	bl	p1_sw3
	eor	x8, x0, x19, lsr #31
	mov	w0, #1                          // =0x1
	eor	x8, x8, x19
	mul	x8, x8, x22
	eor	x1, x8, x8, lsr #31
	str	x1, [x21, :lo12:h]
	bl	line
	ldr	x23, [x21, :lo12:h]
	mov	x19, #-2                        // =0xfffffffffffffffe
	mov	x20, #-154                      // =0xffffffffffffff66
.LBB23_5:                               // =>This Inner Loop Header: Depth=1
	mov	x0, x19
	mov	x1, x20
	bl	p1_sw5
	eor	x8, x23, x0
	add	x20, x20, #77
	add	x19, x19, #1
	mul	x8, x8, x22
	cmp	x20, #2310
	eor	x23, x8, x8, lsr #31
	str	x23, [x21, :lo12:h]
	b.ne	.LBB23_5
// %bb.6:
	mov	x0, #-1                         // =0xffffffffffffffff
	mov	w1, #3                          // =0x3
	bl	p1_sw5
	ldr	x8, [x21, :lo12:h]
	mov	w1, #3                          // =0x3
	eor	x8, x8, x0
	mov	x0, #1099511627776              // =0x10000000000
	mul	x19, x8, x22
	bl	p1_sw5
	eor	x8, x0, x19, lsr #31
	mov	w0, #1000                       // =0x3e8
	mov	w1, #3                          // =0x3
	eor	x8, x8, x19
	mul	x19, x8, x22
	bl	p1_sw5
	mov	x8, x0
	ldr	x23, [sp, #16]                  // 8-byte Reload
	mov	w0, #99                         // =0x63
	eor	x8, x8, x19, lsr #31
	eor	x8, x8, x19
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	mul	x8, x8, x22
	eor	x1, x8, x8, lsr #31
	str	x1, [x21, :lo12:h]
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #64             // 16-byte Folded Reload
	b	line
.Lfunc_end23:
	.size	p1_main, .Lfunc_end23-p1_main
                                        // -- End function
	.p2align	2                               // -- Begin function p1_sw1
	.type	p1_sw1,@function
p1_sw1:                                 // @p1_sw1
// %bb.0:
	mov	x8, #18725                      // =0x4925
	and	x10, x0, #0xfe
	mvn	x9, x1
	movk	x8, #9362, lsl #16
	cmp	x10, #189
	adrp	x14, .LJTI24_0
	add	x14, x14, :lo12:.LJTI24_0
	movk	x8, #37449, lsl #32
	csinc	x10, x0, xzr, ls
	movk	x8, #18724, lsl #48
	mov	w15, #9                         // =0x9
	mov	w16, #2                         // =0x2
	smulh	x12, x0, x8
	mov	x8, #-3689348814741910324       // =0xcccccccccccccccc
	mov	w17, w0
	movk	x8, #52429
	umulh	x11, x0, x8
	eor	x8, x1, x0
	asr	x13, x12, #1
	lsr	x11, x11, #2
	add	x12, x13, x12, lsr #63
	sxtw	x13, w0
	b	.LBB24_3
.LBB24_1:                               //   in Loop: Header=BB24_3 Depth=1
	mov	x1, x9
.LBB24_2:                               //   in Loop: Header=BB24_3 Depth=1
	subs	w15, w15, #1
	add	w17, w17, #4
	b.eq	.LBB24_17
.LBB24_3:                               // =>This Inner Loop Header: Depth=1
	sub	w2, w17, #4
	mov	x18, x1
	cmp	w2, #112
	b.hi	.LBB24_11
// %bb.4:                               //   in Loop: Header=BB24_3 Depth=1
	adr	x3, .LBB24_1
	ldrb	w1, [x14, x2]
	add	x3, x3, x1, lsl #2
	mov	x1, #1099511627776              // =0x10000000000
	br	x3
.LBB24_5:                               //   in Loop: Header=BB24_3 Depth=1
	mov	x1, x11
	b	.LBB24_2
.LBB24_6:                               //   in Loop: Header=BB24_3 Depth=1
	mov	x1, x13
	b	.LBB24_2
.LBB24_7:                               //   in Loop: Header=BB24_3 Depth=1
	eor	x1, x18, #0x8000000000000000
	b	.LBB24_2
.LBB24_8:                               //   in Loop: Header=BB24_3 Depth=1
	mov	x1, x8
	b	.LBB24_2
.LBB24_9:                               //   in Loop: Header=BB24_3 Depth=1
	mov	x1, x12
	b	.LBB24_2
.LBB24_10:                              //   in Loop: Header=BB24_3 Depth=1
	neg	x1, x18
	b	.LBB24_2
.LBB24_11:                              //   in Loop: Header=BB24_3 Depth=1
	add	x1, x18, #73
	b	.LBB24_2
.LBB24_12:                              //   in Loop: Header=BB24_3 Depth=1
	mov	w1, w0
	b	.LBB24_2
.LBB24_13:                              //   in Loop: Header=BB24_3 Depth=1
	add	x1, x18, x0
	b	.LBB24_2
.LBB24_14:                              //   in Loop: Header=BB24_3 Depth=1
	neg	x1, x0
	b	.LBB24_2
.LBB24_15:                              //   in Loop: Header=BB24_3 Depth=1
	cmn	w18, #1
	csel	x1, x0, x16, gt
	b	.LBB24_2
.LBB24_16:                              //   in Loop: Header=BB24_3 Depth=1
	mov	x1, x10
	b	.LBB24_2
.LBB24_17:
	mov	x0, x1
	ret
.Lfunc_end24:
	.size	p1_sw1, .Lfunc_end24-p1_sw1
	.section	.rodata,"a",@progbits
.LJTI24_0:
	.byte	(.LBB24_13-.LBB24_1)>>2
	.byte	(.LBB24_2-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_6-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_6-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_12-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_10-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_16-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_9-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_1-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_1-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_7-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_7-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_15-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_5-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_5-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_5-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_8-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_8-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_11-.LBB24_1)>>2
	.byte	(.LBB24_14-.LBB24_1)>>2
                                        // -- End function
	.text
	.p2align	2                               // -- Begin function p1_sw3
	.type	p1_sw3,@function
p1_sw3:                                 // @p1_sw3
// %bb.0:
	and	x8, x0, #0x3
	adrp	x9, p1_sw3.lab
	add	x9, x9, :lo12:p1_sw3.lab
	ldr	x9, [x9, x8, lsl #3]
	mov	w8, #-20                        // =0xffffffec
	br	x9
.Ltmp1:                                 // Block address taken
.LBB25_1:
	adrp	x9, .Ltmp1
	add	x9, x9, :lo12:.Ltmp1
	cbnz	w8, .LBB25_9
// %bb.2:
	and	w8, w0, #0xffff
	cmp	w8, w1, uxth
	cset	w0, hi
	ret
.Ltmp2:                                 // Block address taken
.LBB25_3:
	adrp	x9, .Ltmp3
	add	x9, x9, :lo12:.Ltmp3
	cbnz	w8, .LBB25_9
// %bb.4:
	mov	w0, #32767                      // =0x7fff
	ret
.Ltmp4:                                 // Block address taken
.LBB25_5:
	adrp	x9, .Ltmp1
	add	x9, x9, :lo12:.Ltmp1
	cbnz	w8, .LBB25_9
// %bb.6:
	ubfx	x0, x0, #7, #1
	ret
.Ltmp3:                                 // Block address taken
.LBB25_7:
	cbz	w8, .LBB25_10
// %bb.8:
	adrp	x9, .Ltmp1
	add	x9, x9, :lo12:.Ltmp1
.LBB25_9:
	add	w8, w8, #1
	br	x9
.LBB25_10:
	mov	w9, #18725                      // =0x4925
	and	w8, w1, #0xff
	movk	w9, #9362, lsl #16
	umull	x9, w8, w9
	lsr	x9, x9, #32
	sub	w9, w9, w9, lsl #3
	add	w0, w8, w9
	ret
.Lfunc_end25:
	.size	p1_sw3, .Lfunc_end25-p1_sw3
                                        // -- End function
	.p2align	2                               // -- Begin function p1_sw5
	.type	p1_sw5,@function
p1_sw5:                                 // @p1_sw5
// %bb.0:
	str	x21, [sp, #-32]!                // 8-byte Folded Spill
	mvn	x9, x1
	mov	x14, #2170205185142300190       // =0x1e1e1e1e1e1e1e1e
	sub	x11, x1, x0
	lsr	x13, x9, #3
	movk	x14, #7711
	lsr	x18, x11, #3
	mov	x8, #-1085102592571150096       // =0xf0f0f0f0f0f0f0f0
	lsl	w10, w0, #5
	mov	w12, #8191                      // =0x1fff
	umulh	x16, x13, x14
	movk	x8, #61681
	mov	x17, #1085102592571150095       // =0xf0f0f0f0f0f0f0f
	lsr	x15, x10, #3
	lsr	x3, x12, x0
	orr	x12, x0, #0x80
	umulh	x4, x18, x14
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	movk	x17, #3856
	lsr	x5, x12, #3
	lsr	x6, x1, #3
	lsr	x19, x0, #3
	umulh	x8, x0, x8
	lsr	x16, x16, #1
	umulh	x2, x15, x17
	add	x16, x16, x16, lsl #4
	lsr	x4, x4, #1
	umulh	x7, x5, x14
	lsr	x8, x8, #4
	sub	x13, x13, x16
	add	x16, x4, x4, lsl #4
	umulh	x20, x6, x14
	add	x8, x8, x8, lsl #4
	sub	x16, x18, x16
	umulh	x21, x19, x14
	add	x14, x2, x2, lsl #4
	lsr	x18, x7, #1
	sub	x8, x0, x8
	umulh	x17, x3, x17
	sub	x14, x15, x14
	adrp	x15, p1_sw5.lab
	add	x15, x15, :lo12:p1_sw5.lab
	lsr	x2, x20, #1
	ldr	x7, [x15, x8, lsl #3]
	add	x8, x18, x18, lsl #4
	mov	w18, #65535                     // =0xffff
	lsr	x4, x21, #1
	add	x20, x2, x2, lsl #4
	lsr	x18, x18, x0
	sub	x2, x5, x8
	mov	w5, #-20                        // =0xffffffec
	mov	x8, x1
	add	x17, x17, x17, lsl #4
	add	x4, x4, x4, lsl #4
	sub	x17, x3, x17
	sub	x3, x6, x20
	sub	x4, x19, x4
	br	x7
.Ltmp5:                                 // Block address taken
.LBB26_1:
	cbz	w5, .LBB26_3
// %bb.2:
	ldr	x6, [x15, x4, lsl #3]
	mov	x8, x0
	b	.LBB26_4
.LBB26_3:
	mov	x8, x0
	b	.LBB26_37
.LBB26_4:
	add	w5, w5, #1
	br	x6
.Ltmp6:                                 // Block address taken
.LBB26_5:                               // =>This Inner Loop Header: Depth=1
	cbz	w5, .LBB26_7
// %bb.6:                               //   in Loop: Header=BB26_5 Depth=1
	ldr	x6, [x15, x3, lsl #3]
	mov	x8, x1
	add	w5, w5, #1
	br	x6
.LBB26_7:
	mov	x8, x1
	b	.LBB26_37
.Ltmp7:                                 // Block address taken
.LBB26_8:                               // =>This Inner Loop Header: Depth=1
	cbz	w5, .LBB26_10
// %bb.9:                               //   in Loop: Header=BB26_8 Depth=1
	ldr	x6, [x15, x2, lsl #3]
	orr	x8, x0, #0x80
	add	w5, w5, #1
	br	x6
.LBB26_10:
	mov	x8, x12
	b	.LBB26_37
.Ltmp8:                                 // Block address taken
.LBB26_11:                              // =>This Inner Loop Header: Depth=1
	cbz	w5, .LBB26_13
// %bb.12:                              //   in Loop: Header=BB26_11 Depth=1
	ldr	x6, [x15, x17, lsl #3]
	mov	x8, x18
	add	w5, w5, #1
	br	x6
.LBB26_13:
	mov	x8, x18
	b	.LBB26_37
.Ltmp9:                                 // Block address taken
.LBB26_14:
	adrp	x6, .Ltmp7
	add	x6, x6, :lo12:.Ltmp7
	mov	w8, #25                         // =0x19
	cbnz	w5, .LBB26_4
	b	.LBB26_37
.Ltmp10:                                // Block address taken
.LBB26_15:
	mov	x8, xzr
	adrp	x6, .Ltmp5
	add	x6, x6, :lo12:.Ltmp5
	cbnz	w5, .LBB26_4
	b	.LBB26_37
.Ltmp11:                                // Block address taken
.LBB26_16:
.Ltmp12:                                // Block address taken
.LBB26_17:                              // =>This Inner Loop Header: Depth=1
	cbz	w5, .LBB26_19
// %bb.18:                              //   in Loop: Header=BB26_17 Depth=1
	ldr	x6, [x15, x13, lsl #3]
	mvn	x8, x1
	add	w5, w5, #1
	br	x6
.LBB26_19:
	mov	x8, x9
	b	.LBB26_37
.Ltmp13:                                // Block address taken
.LBB26_20:                              // =>This Inner Loop Header: Depth=1
	cbz	w5, .LBB26_22
// %bb.21:                              //   in Loop: Header=BB26_20 Depth=1
	ldr	x6, [x15, x16, lsl #3]
	sub	x8, x1, x0
	add	w5, w5, #1
	br	x6
.LBB26_22:
	mov	x8, x11
	b	.LBB26_37
.Ltmp14:                                // Block address taken
.LBB26_23:                              // =>This Inner Loop Header: Depth=1
	mov	w6, #18725                      // =0x4925
	and	w8, w8, #0xff
	movk	w6, #9362, lsl #16
	umull	x8, w8, w6
	lsr	x8, x8, #32
	cbz	w5, .LBB26_37
// %bb.24:                              //   in Loop: Header=BB26_23 Depth=1
	lsr	x6, x8, #3
	add	w5, w5, #1
	ldr	x6, [x15, x6, lsl #3]
	br	x6
.Ltmp15:                                // Block address taken
.LBB26_25:                              // =>This Inner Loop Header: Depth=1
	cbz	w5, .LBB26_27
// %bb.26:                              //   in Loop: Header=BB26_25 Depth=1
	ldr	x6, [x15, x14, lsl #3]
	mov	x8, x10
	add	w5, w5, #1
	br	x6
.LBB26_27:
	mov	x8, x10
	b	.LBB26_37
.Ltmp16:                                // Block address taken
.LBB26_28:
	sxtb	w8, w8
	add	w8, w8, w8, lsl #6
	asr	w6, w8, #13
	add	w8, w6, w8, lsr #31
	sxtw	x8, w8
	cbz	w5, .LBB26_37
.LBB26_29:
	lsr	x6, x8, #3
	mov	x7, #2170205185142300190        // =0x1e1e1e1e1e1e1e1e
	add	w5, w5, #1
	movk	x7, #7711
	umulh	x7, x6, x7
	lsr	x7, x7, #1
	add	x7, x7, x7, lsl #4
	sub	x6, x6, x7
	ldr	x6, [x15, x6, lsl #3]
	br	x6
.Ltmp17:                                // Block address taken
.LBB26_30:
	adrp	x6, .Ltmp5
	add	x6, x6, :lo12:.Ltmp5
	mov	w8, #1                          // =0x1
	cbnz	w5, .LBB26_4
	b	.LBB26_37
.Ltmp18:                                // Block address taken
.LBB26_31:
	cbnz	w5, .LBB26_29
	b	.LBB26_37
.Ltmp19:                                // Block address taken
.LBB26_32:                              // =>This Inner Loop Header: Depth=1
	and	w6, w8, #0x7
	lsr	w8, w8, w6
	cbz	w5, .LBB26_37
// %bb.33:                              //   in Loop: Header=BB26_32 Depth=1
	lsr	x6, x8, #3
	mov	x7, #1085102592571150095        // =0xf0f0f0f0f0f0f0f
	add	w5, w5, #1
	movk	x7, #3856
	umulh	x7, x6, x7
	add	x7, x7, x7, lsl #4
	sub	x6, x6, x7
	ldr	x6, [x15, x6, lsl #3]
	br	x6
.Ltmp20:                                // Block address taken
.LBB26_34:                              // =>This Inner Loop Header: Depth=1
	cmp	x8, x0
	cset	w8, ge
	cbz	w5, .LBB26_37
// %bb.35:                              //   in Loop: Header=BB26_34 Depth=1
	adrp	x6, .Ltmp5
	add	x6, x6, :lo12:.Ltmp5
	add	w5, w5, #1
	br	x6
.Ltmp21:                                // Block address taken
.LBB26_36:
	adrp	x6, .Ltmp19
	add	x6, x6, :lo12:.Ltmp19
	mov	x8, #-1                         // =0xffffffffffffffff
	cbnz	w5, .LBB26_4
.LBB26_37:
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	mov	x0, x8
	ldr	x21, [sp], #32                  // 8-byte Folded Reload
	ret
.Lfunc_end26:
	.size	p1_sw5, .Lfunc_end26-p1_sw5
                                        // -- End function
	.p2align	2                               // -- Begin function line
	.type	line,@function
line:                                   // @line
// %bb.0:
	sub	sp, sp, #80
	mov	w10, #10                        // =0xa
	mov	x11, sp
	mov	x9, x1
	mov	w8, w0
	strb	w10, [sp, #63]
	add	x0, x11, #60
	mov	w1, #4                          // =0x4
	adrp	x10, .L.str
	add	x10, x10, :lo12:.L.str
	stp	x29, x30, [sp, #64]             // 16-byte Folded Spill
	add	x29, sp, #64
.LBB27_1:                               // =>This Inner Loop Header: Depth=1
	and	x11, x9, #0xf
	add	x1, x1, #1
	lsr	x9, x9, #4
	ldrb	w11, [x10, x11]
	cmp	w1, #20
	strb	w11, [x0, #2]
	sub	x0, x0, #1
	b.ne	.LBB27_1
// %bb.2:
	mov	w9, #32                         // =0x20
	mov	w10, #10                        // =0xa
	strb	w9, [x0, #2]
	mov	w9, #52429                      // =0xcccd
	movk	w9, #52428, lsl #16
.LBB27_3:                               // =>This Inner Loop Header: Depth=1
	mov	w11, w8
	umull	x8, w8, w9
	add	x1, x1, #1
	cmp	w11, #9
	lsr	x8, x8, #35
	msub	w12, w8, w10, w11
	orr	w12, w12, #0x30
	strb	w12, [x0, #1]
	sub	x0, x0, #1
	b.hi	.LBB27_3
// %bb.4:
	mov	w8, #11825                      // =0x2e31
	strh	w8, [x0]
	bl	put
	ldp	x29, x30, [sp, #64]             // 16-byte Folded Reload
	add	sp, sp, #80
	ret
.Lfunc_end27:
	.size	line, .Lfunc_end27-line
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
.Lfunc_end28:
	.size	put, .Lfunc_end28-put
                                        // -- End function
	.type	h,@object                       // @h
	.local	h
	.comm	h,8,8
	.type	p1_sw3.lab,@object              // @p1_sw3.lab
	.section	.data.rel.ro,"aw",@progbits
	.p2align	3, 0x0
p1_sw3.lab:
	.xword	.Ltmp1
	.xword	.Ltmp2
	.xword	.Ltmp4
	.xword	.Ltmp3
	.size	p1_sw3.lab, 32

	.type	.L.str,@object                  // @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"0123456789abcdef"
	.size	.L.str, 17

	.type	p1_sw5.lab,@object              // @p1_sw5.lab
	.section	.data.rel.ro,"aw",@progbits
	.p2align	3, 0x0
p1_sw5.lab:
	.xword	.Ltmp5
	.xword	.Ltmp21
	.xword	.Ltmp6
	.xword	.Ltmp7
	.xword	.Ltmp8
	.xword	.Ltmp9
	.xword	.Ltmp10
	.xword	.Ltmp12
	.xword	.Ltmp13
	.xword	.Ltmp14
	.xword	.Ltmp15
	.xword	.Ltmp16
	.xword	.Ltmp17
	.xword	.Ltmp18
	.xword	.Ltmp19
	.xword	.Ltmp11
	.xword	.Ltmp20
	.size	p1_sw5.lab, 136

