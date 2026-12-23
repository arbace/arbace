# allmach.113.c as clang 23.1.5 compiles it (the set's flags, -S), but for its .file, .ident, .note and .addrsig (doc/core/SPEC.md §47.10): a switch of 64-bit addresses in .data.rel.ro (p113_sw5, -O1)
# exit: 0
# judge: cpu
# stdout: "113.1 5dac2364d819630e\n113.99 d72740bced78ec99\n"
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
	bl	p113_main
	mov	w0, wzr
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.Lfunc_end22:
	.size	main, .Lfunc_end22-main
                                        // -- End function
	.p2align	2                               // -- Begin function p113_main
	.type	p113_main,@function
p113_main:                              // @p113_main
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
	bl	p113_sw1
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
	str	x23, [x21, :lo12:h]
	bl	p113_sw1
	eor	x8, x23, x0
	mov	x0, #1099511627776              // =0x10000000000
	mov	w1, #3                          // =0x3
	mul	x19, x8, x22
	bl	p113_sw1
	eor	x8, x0, x19, lsr #31
	mov	w0, #1000                       // =0x3e8
	mov	w1, #3                          // =0x3
	eor	x8, x8, x19
	mul	x20, x8, x22
	bl	p113_sw1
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
	bl	p113_sw3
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
	bl	p113_sw3
	ldr	x8, [x21, :lo12:h]
	mov	w1, #3                          // =0x3
	eor	x8, x8, x0
	mov	x0, #1099511627776              // =0x10000000000
	mul	x19, x8, x22
	bl	p113_sw3
	eor	x8, x0, x19, lsr #31
	mov	w0, #1000                       // =0x3e8
	mov	w1, #3                          // =0x3
	eor	x8, x8, x19
	mul	x19, x8, x22
	bl	p113_sw3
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
	bl	p113_sw5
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
	bl	p113_sw5
	ldr	x8, [x21, :lo12:h]
	mov	w1, #3                          // =0x3
	eor	x8, x8, x0
	mov	x0, #1099511627776              // =0x10000000000
	mul	x19, x8, x22
	bl	p113_sw5
	eor	x8, x0, x19, lsr #31
	mov	w0, #1000                       // =0x3e8
	mov	w1, #3                          // =0x3
	eor	x8, x8, x19
	mul	x19, x8, x22
	bl	p113_sw5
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
	.size	p113_main, .Lfunc_end23-p113_main
                                        // -- End function
	.p2align	2                               // -- Begin function p113_sw1
	.type	p113_sw1,@function
p113_sw1:                               // @p113_sw1
// %bb.0:
	mov	x8, x0
	mov	x0, x1
	and	w9, w8, #0xff
	sub	w9, w9, #3
	cmp	w9, #110
	b.hi	.LBB24_14
// %bb.1:
	adrp	x10, .LJTI24_0
	add	x10, x10, :lo12:.LJTI24_0
	adr	x11, .LBB24_2
	ldrb	w12, [x10, x9]
	add	x11, x11, x12, lsl #2
	br	x11
.LBB24_2:
	mvn	x0, x0
	ret
.LBB24_3:
	mov	x0, xzr
	ret
.LBB24_4:
	lsr	w0, w8, #22
	ret
.LBB24_5:
	mov	x0, #-9223372036854775808       // =0x8000000000000000
	ret
.LBB24_6:
	and	w9, w0, #0xfffe
	and	w8, w8, #0xffff
	orr	w9, w9, #0x1
	udiv	w10, w8, w9
	msub	w0, w10, w9, w8
	ret
.LBB24_7:
	mov	w9, #13108                      // =0x3334
	and	w8, w0, #0xff
	movk	w9, #13107, lsl #16
	umull	x8, w8, w9
	lsr	x0, x8, #32
	ret
.LBB24_8:
	orr	x0, x8, #0x7fff
	ret
.LBB24_9:
	neg	x0, x0
	ret
.LBB24_10:
	asr	x0, x0, #7
	ret
.LBB24_11:
	mov	x0, #-8                         // =0xfffffffffffffff8
	ret
.LBB24_12:
	lsl	x9, x8, #16
	sub	x0, x9, x8
	ret
.LBB24_13:
	lsl	w0, w8, #18
	ret
.LBB24_14:
	add	x0, x0, #31
.LBB24_15:
	ret
.Lfunc_end24:
	.size	p113_sw1, .Lfunc_end24-p113_sw1
	.section	.rodata,"a",@progbits
.LJTI24_0:
	.byte	(.LBB24_15-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_2-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_6-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_3-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_3-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_7-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_8-.LBB24_2)>>2
	.byte	(.LBB24_9-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_13-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_11-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_5-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_4-.LBB24_2)>>2
	.byte	(.LBB24_2-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_14-.LBB24_2)>>2
	.byte	(.LBB24_10-.LBB24_2)>>2
	.byte	(.LBB24_12-.LBB24_2)>>2
                                        // -- End function
	.text
	.p2align	2                               // -- Begin function p113_sw3
	.type	p113_sw3,@function
p113_sw3:                               // @p113_sw3
// %bb.0:
	str	x19, [sp, #-16]!                // 8-byte Folded Spill
	mov	x8, #20165                      // =0x4ec5
	mov	x9, #10083                      // =0x2763
	lsr	x13, x0, #3
	movk	x8, #50412, lsl #16
	movk	x9, #25206, lsl #16
	lsl	x11, x0, #32
	movk	x8, #60494, lsl #32
	movk	x9, #30247, lsl #32
	ubfx	x14, x1, #2, #61
	movk	x8, #20164, lsl #48
	movk	x9, #10082, lsl #48
	sub	x11, x11, x0
	umulh	x8, x0, x8
	lsr	x3, x11, #3
	and	w10, w0, #0x7
	lsr	w10, w0, w10
	mov	x12, #5042                      // =0x13b2
	lsl	x5, x0, #2
	umulh	x15, x13, x9
	mov	w18, #13                        // =0xd
	movk	x12, #45371, lsl #16
	lsr	x17, x10, #3
	movk	x12, #15123, lsl #32
	lsr	w6, w5, #3
	umulh	x16, x14, x9
	movk	x12, #5041, lsl #48
	lsr	x8, x8, #2
	umulh	x4, x3, x9
	lsr	x15, x15, #1
	msub	x8, x8, x18, x0
	msub	x13, x15, x18, x13
	lsr	x15, x16, #1
	adrp	x16, p113_sw3.lab
	add	x16, x16, :lo12:p113_sw3.lab
	umulh	x2, x17, x12
	ldr	x7, [x16, x8, lsl #3]
	mov	x8, x1
	msub	x14, x15, x18, x14
	lsr	x15, x4, #1
	umulh	x4, x6, x12
	msub	x15, x15, x18, x3
	mov	w3, w5
	mov	w5, #-20                        // =0xffffffec
	umsubl	x17, w2, w18, x17
	umsubl	x2, w4, w18, x6
	lsl	x18, x1, #1
	and	w4, w0, #0xff
	br	x7
.Ltmp1:                                 // Block address taken
.LBB25_1:
	and	x8, x8, #0xff
	cmp	x8, #7
	mov	w8, #-2147483648                // =0x80000000
	csel	x8, x8, x1, eq
	cbz	w5, .LBB25_31
// %bb.2:
	lsr	x6, x8, #3
	mov	w19, #13                        // =0xd
	umulh	x7, x6, x9
	lsr	x7, x7, #1
	msub	x6, x7, x19, x6
	ldr	x6, [x16, x6, lsl #3]
.LBB25_3:
	add	w5, w5, #1
	br	x6
.Ltmp2:                                 // Block address taken
.LBB25_4:                               // =>This Inner Loop Header: Depth=1
	cbz	w5, .LBB25_29
// %bb.5:                               //   in Loop: Header=BB25_4 Depth=1
	ldr	x6, [x16, x13, lsl #3]
	add	w5, w5, #1
	mov	x8, x0
	br	x6
.Ltmp3:                                 // Block address taken
.LBB25_6:                               // =>This Inner Loop Header: Depth=1
	cbz	w5, .LBB25_8
// %bb.7:                               //   in Loop: Header=BB25_6 Depth=1
	ldr	x6, [x16, x2, lsl #3]
	add	w5, w5, #1
	mov	x8, x3
	br	x6
.LBB25_8:
	mov	x8, x3
	b	.LBB25_31
.Ltmp4:                                 // Block address taken
.LBB25_9:                               // =>This Inner Loop Header: Depth=1
	cbz	w5, .LBB25_11
// %bb.10:                              //   in Loop: Header=BB25_9 Depth=1
	ldr	x6, [x16, x15, lsl #3]
	add	w5, w5, #1
	mov	x8, x11
	br	x6
.LBB25_11:
	mov	x8, x11
	b	.LBB25_31
.Ltmp5:                                 // Block address taken
.LBB25_12:                              // =>This Inner Loop Header: Depth=1
	and	w8, w8, #0xfe
	orr	w8, w8, #0x1
	udiv	w6, w4, w8
	msub	w8, w6, w8, w4
	cbz	w5, .LBB25_31
// %bb.13:                              //   in Loop: Header=BB25_12 Depth=1
	lsr	x6, x8, #3
	mov	w19, #13                        // =0xd
	add	w5, w5, #1
	umulh	x7, x6, x12
	umsubl	x6, w7, w19, x6
	ldr	x6, [x16, x6, lsl #3]
	br	x6
.Ltmp6:                                 // Block address taken
.LBB25_14:                              // =>This Inner Loop Header: Depth=1
	ubfiz	x8, x8, #3, #8
	cbz	w5, .LBB25_31
// %bb.15:                              //   in Loop: Header=BB25_14 Depth=1
	lsr	x6, x8, #3
	mov	w19, #13                        // =0xd
	add	w5, w5, #1
	umulh	x7, x6, x12
	umsubl	x6, w7, w19, x6
	ldr	x6, [x16, x6, lsl #3]
	br	x6
.Ltmp7:                                 // Block address taken
.LBB25_16:                              // =>This Inner Loop Header: Depth=1
	add	x8, x8, x1
	cbz	w5, .LBB25_31
// %bb.17:                              //   in Loop: Header=BB25_16 Depth=1
	lsr	x6, x8, #3
	mov	w19, #13                        // =0xd
	add	w5, w5, #1
	umulh	x7, x6, x9
	lsr	x7, x7, #1
	msub	x6, x7, x19, x6
	ldr	x6, [x16, x6, lsl #3]
	br	x6
.Ltmp8:                                 // Block address taken
.LBB25_18:
	adrp	x6, .Ltmp9
	add	x6, x6, :lo12:.Ltmp9
	mov	w8, #255                        // =0xff
	cbnz	w5, .LBB25_3
	b	.LBB25_31
.Ltmp10:                                // Block address taken
.LBB25_19:                              // =>This Inner Loop Header: Depth=1
	mov	x8, #-9223372036854775681       // =0x800000000000007f
	cbz	w5, .LBB25_31
// %bb.20:                              //   in Loop: Header=BB25_19 Depth=1
	adrp	x6, .Ltmp4
	add	x6, x6, :lo12:.Ltmp4
	add	w5, w5, #1
	br	x6
.Ltmp11:                                // Block address taken
.LBB25_21:                              // =>This Inner Loop Header: Depth=1
	cbz	w5, .LBB25_23
// %bb.22:                              //   in Loop: Header=BB25_21 Depth=1
	ldr	x6, [x16, x14, lsl #3]
	add	w5, w5, #1
	mov	x8, x18
	br	x6
.LBB25_23:
	mov	x8, x18
	b	.LBB25_31
.Ltmp12:                                // Block address taken
.LBB25_24:                              // =>This Inner Loop Header: Depth=1
	cbz	w5, .LBB25_29
// %bb.25:                              //   in Loop: Header=BB25_24 Depth=1
	ldr	x6, [x16, x13, lsl #3]
	add	w5, w5, #1
	mov	x8, x0
	br	x6
.Ltmp13:                                // Block address taken
.LBB25_26:                              // =>This Inner Loop Header: Depth=1
	cbz	w5, .LBB25_30
// %bb.27:                              //   in Loop: Header=BB25_26 Depth=1
	ldr	x6, [x16, x17, lsl #3]
	add	w5, w5, #1
	mov	x8, x10
	br	x6
.Ltmp9:                                 // Block address taken
.LBB25_28:
	adrp	x6, .Ltmp7
	add	x6, x6, :lo12:.Ltmp7
	mov	w8, #67108864                   // =0x4000000
	cbnz	w5, .LBB25_3
	b	.LBB25_31
.LBB25_29:
	mov	x8, x0
	b	.LBB25_31
.LBB25_30:
	mov	x8, x10
.LBB25_31:
	mov	x0, x8
	ldr	x19, [sp], #16                  // 8-byte Folded Reload
	ret
.Lfunc_end25:
	.size	p113_sw3, .Lfunc_end25-p113_sw3
                                        // -- End function
	.p2align	2                               // -- Begin function p113_sw5
	.type	p113_sw5,@function
p113_sw5:                               // @p113_sw5
// %bb.0:
	orr	x8, x0, #0x1
	lsl	x11, x0, x0
	mov	w9, #9                          // =0x9
	udiv	x10, x0, x8
	adrp	x12, .LJTI26_0
	add	x12, x12, :lo12:.LJTI26_0
	msub	x10, x10, x8, x0
	mov	x8, x1
	b	.LBB26_3
.LBB26_1:                               //   in Loop: Header=BB26_3 Depth=1
	mov	x8, x1
.LBB26_2:                               //   in Loop: Header=BB26_3 Depth=1
	subs	w9, w9, #1
	add	w0, w0, #1
	b.eq	.LBB26_16
.LBB26_3:                               // =>This Inner Loop Header: Depth=1
	cmp	w0, #16
	mov	x13, x8
	b.hi	.LBB26_10
// %bb.4:                               //   in Loop: Header=BB26_3 Depth=1
	mov	w8, w0
	adr	x14, .LBB26_1
	ldrb	w15, [x12, x8]
	add	x14, x14, x15, lsl #2
	mov	w8, #1                          // =0x1
	br	x14
.LBB26_5:                               //   in Loop: Header=BB26_3 Depth=1
	mov	x8, x10
	b	.LBB26_2
.LBB26_6:                               //   in Loop: Header=BB26_3 Depth=1
	lsl	x8, x13, #8
	b	.LBB26_2
.LBB26_7:                               //   in Loop: Header=BB26_3 Depth=1
	mov	x8, xzr
	b	.LBB26_2
.LBB26_8:                               //   in Loop: Header=BB26_3 Depth=1
	neg	x8, x1
	b	.LBB26_2
.LBB26_9:                               //   in Loop: Header=BB26_3 Depth=1
	orr	x8, x1, #0xffffffff
	b	.LBB26_2
.LBB26_10:                              //   in Loop: Header=BB26_3 Depth=1
	add	x8, x13, #86
	b	.LBB26_2
.LBB26_11:                              //   in Loop: Header=BB26_3 Depth=1
	mov	x8, x11
	b	.LBB26_2
.LBB26_12:                              //   in Loop: Header=BB26_3 Depth=1
	add	x8, x13, x1
	b	.LBB26_2
.LBB26_13:                              //   in Loop: Header=BB26_3 Depth=1
	cmp	x13, x1
	cset	w8, ne
	b	.LBB26_2
.LBB26_14:                              //   in Loop: Header=BB26_3 Depth=1
	sub	x8, x1, #1
	b	.LBB26_2
.LBB26_15:                              //   in Loop: Header=BB26_3 Depth=1
	cmn	w13, #1
	csel	x8, x1, x13, gt
	b	.LBB26_2
.LBB26_16:
	mov	x0, x8
	ret
.Lfunc_end26:
	.size	p113_sw5, .Lfunc_end26-p113_sw5
	.section	.rodata,"a",@progbits
.LJTI26_0:
	.byte	(.LBB26_11-.LBB26_1)>>2
	.byte	(.LBB26_10-.LBB26_1)>>2
	.byte	(.LBB26_10-.LBB26_1)>>2
	.byte	(.LBB26_8-.LBB26_1)>>2
	.byte	(.LBB26_14-.LBB26_1)>>2
	.byte	(.LBB26_15-.LBB26_1)>>2
	.byte	(.LBB26_9-.LBB26_1)>>2
	.byte	(.LBB26_12-.LBB26_1)>>2
	.byte	(.LBB26_2-.LBB26_1)>>2
	.byte	(.LBB26_13-.LBB26_1)>>2
	.byte	(.LBB26_5-.LBB26_1)>>2
	.byte	(.LBB26_5-.LBB26_1)>>2
	.byte	(.LBB26_1-.LBB26_1)>>2
	.byte	(.LBB26_7-.LBB26_1)>>2
	.byte	(.LBB26_1-.LBB26_1)>>2
	.byte	(.LBB26_6-.LBB26_1)>>2
	.byte	(.LBB26_6-.LBB26_1)>>2
                                        // -- End function
	.text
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
	add	x0, x11, #61
	mov	w1, #3                          // =0x3
	adrp	x10, .L.str
	add	x10, x10, :lo12:.L.str
	stp	x29, x30, [sp, #64]             // 16-byte Folded Spill
	add	x29, sp, #64
.LBB27_1:                               // =>This Inner Loop Header: Depth=1
	and	x11, x9, #0xf
	add	x1, x1, #1
	lsr	x9, x9, #4
	ldrb	w11, [x10, x11]
	cmp	w1, #19
	strb	w11, [x0, #1]
	sub	x0, x0, #1
	b.ne	.LBB27_1
// %bb.2:
	mov	w9, #32                         // =0x20
	mov	w10, #10                        // =0xa
	strb	w9, [x0, #1]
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
	strb	w12, [x0], #-1
	b.hi	.LBB27_3
// %bb.4:
	mov	w8, #46                         // =0x2e
	mov	w10, #113                       // =0x71
	mov	w9, #10                         // =0xa
	strb	w8, [x0]
	mov	w8, #52429                      // =0xcccd
	movk	w8, #52428, lsl #16
.LBB27_5:                               // =>This Inner Loop Header: Depth=1
	mov	w11, w10
	umull	x10, w10, w8
	add	x1, x1, #1
	cmp	w11, #9
	lsr	x10, x10, #35
	msub	w12, w10, w9, w11
	orr	w12, w12, #0x30
	strb	w12, [x0, #-1]!
	b.hi	.LBB27_5
// %bb.6:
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
	.type	p113_sw3.lab,@object            // @p113_sw3.lab
	.section	.data.rel.ro,"aw",@progbits
	.p2align	3, 0x0
p113_sw3.lab:
	.xword	.Ltmp1
	.xword	.Ltmp2
	.xword	.Ltmp3
	.xword	.Ltmp4
	.xword	.Ltmp5
	.xword	.Ltmp9
	.xword	.Ltmp6
	.xword	.Ltmp7
	.xword	.Ltmp8
	.xword	.Ltmp10
	.xword	.Ltmp11
	.xword	.Ltmp12
	.xword	.Ltmp13
	.size	p113_sw3.lab, 104

	.type	.L.str,@object                  // @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"0123456789abcdef"
	.size	.L.str, 17

