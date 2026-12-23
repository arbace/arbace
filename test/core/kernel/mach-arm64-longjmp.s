# mach-longjmp.c's PART 1 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.13): a jump over 0, 1 and 5 frames, a value of 0, one buffer three times, six frames' buffers, through a pointer, two landings
# exit: 0
                                        // Start of file scope inline assembly
	.text
	.globl	_start
_start:
	mov	x29, #0                         // =0x0
	mov	x30, #0                         // =0x0
	bl	main
	mov	x8, #94                         // =0x5e
	svc	#0
	brk	#0x1
	.type	setjmp,@function
setjmp:
	stp	x19, x20, [x0]
	stp	x21, x22, [x0, #16]
	stp	x23, x24, [x0, #32]
	stp	x25, x26, [x0, #48]
	stp	x27, x28, [x0, #64]
	stp	x29, x30, [x0, #80]
	mov	x2, sp
	str	x2, [x0, #104]
	stp	d8, d9, [x0, #112]
	stp	d10, d11, [x0, #128]
	stp	d12, d13, [x0, #144]
	stp	d14, d15, [x0, #160]
	mov	x0, #0                          // =0x0
	ret
	.type	longjmp,@function
longjmp:
	ldp	x19, x20, [x0]
	ldp	x21, x22, [x0, #16]
	ldp	x23, x24, [x0, #32]
	ldp	x25, x26, [x0, #48]
	ldp	x27, x28, [x0, #64]
	ldp	x29, x30, [x0, #80]
	ldr	x2, [x0, #104]
	mov	sp, x2
	ldp	d8, d9, [x0, #112]
	ldp	d10, d11, [x0, #128]
	ldp	d12, d13, [x0, #144]
	ldp	d14, d15, [x0, #160]
	cmp	w1, #0
	csinc	w0, w1, wzr, ne
	br	x30
	.type	sigsetjmp,@function
sigsetjmp:
	cbz	x1, setjmp
	str	x30, [x0, #176]
	str	x19, [x0, #192]
	mov	x19, x0
	bl	setjmp
	mov	w1, w0
	mov	x0, x19
	ldr	x30, [x0, #176]
	ldr	x19, [x0, #192]
	b	sigsetjmp_tail
	.type	restorer,@function
restorer:
	mov	x8, #139                        // =0x8b
	svc	#0
	brk	#0x1
                                        // End of file scope inline assembly
	.globl	sigsetjmp_tail                  // -- Begin function sigsetjmp_tail
	.p2align	2
	.type	sigsetjmp_tail,@function
sigsetjmp_tail:                         // @sigsetjmp_tail
// %bb.0:
	add	x8, x0, #272
	cmp	w1, #0
	mov	w0, #2                          // =0x2
	mov	w9, w1
	csel	x1, xzr, x8, eq
	csel	x2, x8, xzr, eq
	mov	w8, #135                        // =0x87
	mov	w3, #8                          // =0x8
	//APP
	svc	#0
	//NO_APP
	mov	w0, w9
	ret
.Lfunc_end0:
	.size	sigsetjmp_tail, .Lfunc_end0-sigsetjmp_tail
                                        // -- End function
	.globl	main                            // -- Begin function main
	.p2align	2
	.type	main,@function
main:                                   // @main
// %bb.0:
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	w0, wzr
	mov	w1, #4                          // =0x4
	mov	w2, #21                         // =0x15
	mov	x29, sp
	bl	over
	cmp	w0, #4
	b.ne	.LBB1_12
// %bb.1:
	mov	w0, #1                          // =0x1
	mov	w1, #6                          // =0x6
	mov	w2, #22                         // =0x16
	bl	over
	cmp	w0, #6
	b.ne	.LBB1_13
// %bb.2:
	mov	w0, #5                          // =0x5
	mov	w1, #7                          // =0x7
	mov	w2, #23                         // =0x17
	bl	over
	cmp	w0, #7
	b.ne	.LBB1_14
// %bb.3:
	mov	w0, #1                          // =0x1
	mov	w1, wzr
	mov	w2, #24                         // =0x18
	bl	over
	cmp	w0, #1
	b.ne	.LBB1_15
// %bb.4:
	mov	w0, #3                          // =0x3
	mov	w1, #-9                         // =0xfffffff7
	mov	w2, #25                         // =0x19
	bl	over
	cmn	w0, #9
	b.ne	.LBB1_16
// %bb.5:
	bl	twice
	cmp	w0, #3
	b.ne	.LBB1_17
// %bb.6:
	mov	x0, xzr
	mov	w1, #1                          // =0x1
	mov	w2, #6                          // =0x6
	bl	nest
	cmp	w0, #610
	b.ne	.LBB1_18
// %bb.7:
	mov	x0, xzr
	mov	w1, #1                          // =0x1
	mov	w2, #3                          // =0x3
	bl	nest
	cmp	w0, #307
	b.ne	.LBB1_19
// %bb.8:
	mov	x0, xzr
	mov	w1, #1                          // =0x1
	mov	w2, #1                          // =0x1
	bl	nest
	cmp	w0, #105
	b.ne	.LBB1_20
// %bb.9:
	bl	two
	cmp	w0, #4
	b.ne	.LBB1_21
// %bb.10:
	bl	again
	cmp	w0, #11
	b.ne	.LBB1_22
// %bb.11:
	adrp	x8, came_back
	ldr	w8, [x8, :lo12:came_back]
	cmp	w8, #0
	mov	w8, #12                         // =0xc
	csel	w0, wzr, w8, eq
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB1_12:
	mov	w0, #1                          // =0x1
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB1_13:
	mov	w0, #2                          // =0x2
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB1_14:
	mov	w0, #3                          // =0x3
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB1_15:
	mov	w0, #4                          // =0x4
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB1_16:
	mov	w0, #5                          // =0x5
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB1_17:
	mov	w0, #6                          // =0x6
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB1_18:
	mov	w0, #7                          // =0x7
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB1_19:
	mov	w0, #8                          // =0x8
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB1_20:
	mov	w0, #9                          // =0x9
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB1_21:
	mov	w0, #10                         // =0xa
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB1_22:
	mov	w0, #11                         // =0xb
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        // -- End function
	.p2align	2                               // -- Begin function over
	.type	over,@function
over:                                   // @over
// %bb.0:
	sub	sp, sp, #80
	stp	x22, x21, [sp, #48]             // 16-byte Folded Spill
	add	x22, x2, x2, lsl #2
	mov	w21, w1
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	stp	x24, x23, [sp, #32]             // 16-byte Folded Spill
	mov	x24, x22
	mov	x23, x2
	stp	x20, x19, [sp, #64]             // 16-byte Folded Spill
	mov	w20, w0
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	x19, x2
	//APP
	//NO_APP
	//APP
	//NO_APP
	stur	wzr, [x29, #-4]
	bl	setjmp
	ldur	w8, [x29, #-4]
	add	w8, w8, #1
	stur	w8, [x29, #-4]
	cbz	w0, .LBB2_4
// %bb.1:
	ldur	w8, [x29, #-4]
	cmp	x24, x22
	ccmp	w8, #2, #0, eq
	b.ne	.LBB2_3
// %bb.2:
	scvtf	d0, x23, #2
	fmov	d1, #4.00000000
	fmul	d0, d0, d1
	ucvtf	d1, x19
	fcmp	d0, d1
	b.eq	.LBB2_5
.LBB2_3:
	mov	w0, #-2                         // =0xfffffffe
	b	.LBB2_5
.LBB2_4:
	mov	w8, w21
	add	x2, x19, #1
	add	x3, x19, #2
	sxtw	x1, w8
	mov	w0, w20
	bl	deep
	mov	w0, #-1                         // =0xffffffff
.LBB2_5:
	ldp	x20, x19, [sp, #64]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #48]             // 16-byte Folded Reload
	ldp	x24, x23, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #80
	ret
.Lfunc_end2:
	.size	over, .Lfunc_end2-over
                                        // -- End function
	.p2align	2                               // -- Begin function twice
	.type	twice,@function
twice:                                  // @twice
// %bb.0:
	sub	sp, sp, #32
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	adrp	x0, A
	add	x0, x0, :lo12:A
	stur	wzr, [x29, #-4]
	bl	setjmp
	ldur	w8, [x29, #-4]
	cmp	w0, w8
	b.ne	.LBB3_4
// %bb.1:
	ldur	w8, [x29, #-4]
	cmp	w8, #2
	b.gt	.LBB3_3
// %bb.2:
	ldur	w8, [x29, #-4]
	mov	w9, #9                          // =0x9
	mov	w3, w9
	add	w8, w8, #1
	stur	w8, [x29, #-4]
	mov	w8, #7                          // =0x7
	ldur	w0, [x29, #-4]
	ldursw	x1, [x29, #-4]
	mov	w2, w8
	bl	deep
.LBB3_3:
	ldur	w0, [x29, #-4]
	b	.LBB3_5
.LBB3_4:
	mov	w0, #-1                         // =0xffffffff
.LBB3_5:
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #32
	ret
.Lfunc_end3:
	.size	twice, .Lfunc_end3-twice
                                        // -- End function
	.p2align	2                               // -- Begin function nest
	.type	nest,@function
nest:                                   // @nest
// %bb.0:
	sub	sp, sp, #464
	str	x0, [sp, #400]
	mov	x0, sp
	stp	x29, x30, [sp, #416]            // 16-byte Folded Spill
	add	x29, sp, #416
	str	x28, [sp, #432]                 // 8-byte Spill
	stp	x20, x19, [sp, #448]            // 16-byte Folded Spill
	mov	w19, w2
	mov	w20, w1
	str	w1, [sp, #408]
	bl	setjmp
	cbz	w0, .LBB4_2
// %bb.1:
	mov	w8, #100                        // =0x64
	madd	w0, w20, w8, w0
	b	.LBB4_4
.LBB4_2:
	cmp	w20, #6
	b.eq	.LBB4_5
// %bb.3:
	mov	x0, sp
	add	w1, w20, #1
	mov	w2, w19
	bl	nest
	add	w0, w0, #1
.LBB4_4:
	ldp	x20, x19, [sp, #448]            // 16-byte Folded Reload
	ldr	x28, [sp, #432]                 // 8-byte Reload
	ldp	x29, x30, [sp, #416]            // 16-byte Folded Reload
	add	sp, sp, #464
	ret
.LBB4_5:
	ldr	w8, [sp, #408]
	cmp	w8, w19
	b.ne	.LBB4_7
// %bb.6:
	mov	x0, sp
	mov	w1, #5                          // =0x5
	bl	longjmp
.LBB4_7:
	mov	x8, sp
.LBB4_8:                                // =>This Inner Loop Header: Depth=1
	ldr	x8, [x8, #400]
	ldr	w9, [x8, #408]
	mov	x0, x8
	cmp	w9, w19
	b.ne	.LBB4_8
// %bb.9:
	mov	w1, #5                          // =0x5
	bl	longjmp
.Lfunc_end4:
	.size	nest, .Lfunc_end4-nest
                                        // -- End function
	.p2align	2                               // -- Begin function two
	.type	two,@function
two:                                    // @two
// %bb.0:
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	x29, sp
	bl	setjmp
	mov	w1, w0
	cbnz	w0, .LBB5_2
// %bb.1:
	bl	inner
	mov	w1, #-1                         // =0xffffffff
.LBB5_2:
	mov	w0, w1
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.Lfunc_end5:
	.size	two, .Lfunc_end5-two
                                        // -- End function
	.p2align	2                               // -- Begin function again
	.type	again,@function
again:                                  // @again
// %bb.0:
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	mov	x29, sp
	adrp	x0, A
	add	x0, x0, :lo12:A
	str	x19, [sp, #16]                  // 8-byte Spill
	str	wzr, [x29, #28]
	bl	setjmp
	mov	w19, w0
	cbnz	w0, .LBB6_2
// %bb.1:
	mov	w9, #1                          // =0x1
	mov	w8, #11                         // =0xb
	mov	w0, #2                          // =0x2
	mov	w2, w9
	mov	w1, w8
	mov	x3, x2
	bl	deep
.LBB6_2:
	ldr	w8, [x29, #28]
	cmp	w19, #11
	adrp	x0, B
	add	x0, x0, :lo12:B
	cset	w9, eq
	add	w8, w8, w8, lsl #2
	orr	w8, w9, w8, lsl #1
	str	w8, [x29, #28]
	bl	setjmp
	cbz	w0, .LBB6_4
// %bb.3:
	ldr	w8, [x29, #28]
	cmp	w0, #12
	cset	w9, eq
	add	w8, w8, w8, lsl #2
	orr	w8, w9, w8, lsl #1
	str	w8, [x29, #28]
	ldr	w0, [x29, #28]
	ldr	x19, [sp, #16]                  // 8-byte Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	ret
.LBB6_4:
	mov	w8, #12                         // =0xc
	mov	w0, w8
	bl	jump_b
.Lfunc_end6:
	.size	again, .Lfunc_end6-again
                                        // -- End function
	.p2align	2                               // -- Begin function deep
	.type	deep,@function
deep:                                   // @deep
// %bb.0:
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	x20, x1
	mov	x29, sp
	str	x21, [sp, #16]                  // 8-byte Spill
	cbz	w0, .LBB7_2
// %bb.1:
	add	x8, x2, x2, lsl #1
	mov	x19, x2
	mov	x21, x3
	mov	x1, x20
	eor	x3, x3, x19
	add	x2, x8, w0, sxtw
	sub	w0, w0, #1
	//APP
	//NO_APP
	bl	deep
	madd	x8, x21, x19, x20
	adrp	x9, came_back
	//APP
	//NO_APP
	ldr	w10, [x9, :lo12:came_back]
	add	w10, w10, #1
	str	w10, [x9, :lo12:came_back]
	add	x8, x8, x0
	ldr	x21, [sp, #16]                  // 8-byte Reload
	add	x0, x8, x19
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	ret
.LBB7_2:
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	w1, w20
	bl	longjmp
.Lfunc_end7:
	.size	deep, .Lfunc_end7-deep
                                        // -- End function
	.p2align	2                               // -- Begin function inner
	.type	inner,@function
inner:                                  // @inner
// %bb.0:
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	adrp	x0, B
	add	x0, x0, :lo12:B
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	bl	setjmp
	mov	w19, w0
	adrp	x20, through
	cbnz	w0, .LBB8_2
// %bb.1:
	adrp	x8, jump_b
	add	x8, x8, :lo12:jump_b
	mov	w9, #3                          // =0x3
	str	x8, [x20, :lo12:through]
	mov	w0, w9
	ldr	x8, [x20, :lo12:through]
	blr	x8
.LBB8_2:
	adrp	x8, jump_a
	add	x8, x8, :lo12:jump_a
	str	x8, [x20, :lo12:through]
	add	w8, w19, #1
	ldr	x9, [x20, :lo12:through]
                                        // kill: def $x8 killed $w8
	sxtw	x0, w8
	blr	x9
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	ret
.Lfunc_end8:
	.size	inner, .Lfunc_end8-inner
                                        // -- End function
	.p2align	2                               // -- Begin function jump_b
	.type	jump_b,@function
jump_b:                                 // @jump_b
// %bb.0:
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x1, x0
	adrp	x0, B
	add	x0, x0, :lo12:B
	mov	x29, sp
                                        // kill: def $w1 killed $w1 killed $x1
	bl	longjmp
.Lfunc_end9:
	.size	jump_b, .Lfunc_end9-jump_b
                                        // -- End function
	.p2align	2                               // -- Begin function jump_a
	.type	jump_a,@function
jump_a:                                 // @jump_a
// %bb.0:
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x1, x0
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	x29, sp
                                        // kill: def $w1 killed $w1 killed $x1
	bl	longjmp
.Lfunc_end10:
	.size	jump_a, .Lfunc_end10-jump_a
                                        // -- End function
	.type	came_back,@object               // @came_back
	.local	came_back
	.comm	came_back,4,4
	.type	A,@object                       // @A
	.local	A
	.comm	A,400,8
	.type	B,@object                       // @B
	.local	B
	.comm	B,400,8
	.type	through,@object                 // @through
	.local	through
	.comm	through,8,8
