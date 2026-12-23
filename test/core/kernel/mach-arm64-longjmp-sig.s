# mach-longjmp.c's PART 3 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.13): siglongjmp out of a handler, the mask saved and not, and of two signals of one call's end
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
	sub	sp, sp, #128
	adrp	x8, .L__const.main.a
	add	x8, x8, :lo12:.L__const.main.a
	mov	w10, #10                        // =0xa
	ldp	q0, q1, [x8]
	adrp	x8, .L__const.main.b
	add	x8, x8, :lo12:.L__const.main.b
	stp	x29, x30, [sp, #96]             // 16-byte Folded Spill
	mov	w9, #8                          // =0x8
	stp	x20, x19, [sp, #112]            // 16-byte Folded Spill
	mov	w0, w10
	add	x29, sp, #96
	stp	q0, q1, [sp, #48]
	ldp	q2, q0, [x8]
	mov	w8, #2560                       // =0xa00
	mov	x2, xzr
	mov	w3, w9
                                        // kill: def $x8 killed $w8
	stp	xzr, x8, [sp]
	add	x1, sp, #48
	stp	q2, q0, [sp, #16]
	mov	w8, #134                        // =0x86
                                        // kill: def $x8 killed $w8
	//APP
	svc	#0
	//NO_APP
	cbnz	x0, .LBB1_2
// %bb.1:
	mov	w10, #12                        // =0xc
	mov	w8, #134                        // =0x86
	mov	x2, xzr
	mov	w0, w10
	add	x1, sp, #16
                                        // kill: def $x8 killed $w8
	mov	w3, w9
	//APP
	svc	#0
	//NO_APP
	cbz	x0, .LBB1_4
.LBB1_2:
	mov	w1, #1                          // =0x1
.LBB1_3:
	ldp	x20, x19, [sp, #112]            // 16-byte Folded Reload
	mov	w0, w1
	ldp	x29, x30, [sp, #96]             // 16-byte Folded Reload
	add	sp, sp, #128
	ret
.LBB1_4:
	mov	w8, #5                          // =0x5
	mov	w0, #1                          // =0x1
	mov	w1, w8
	bl	out
	cmp	w0, #10
	b.ne	.LBB1_8
// %bb.5:
	adrp	x19, ran
	ldr	w8, [x19, :lo12:ran]
	cmp	w8, #1
	b.ne	.LBB1_8
// %bb.6:
	mov	x0, xzr
	mov	w8, #135                        // =0x87
	mov	w9, #8                          // =0x8
	stur	xzr, [x29, #-8]
	sub	x2, x29, #8
                                        // kill: def $x8 killed $w8
	mov	w3, w9
	mov	x1, xzr
	//APP
	svc	#0
	//NO_APP
	ldur	x8, [x29, #-8]
	cbz	x8, .LBB1_9
// %bb.7:
	mov	w1, #3                          // =0x3
	b	.LBB1_3
.LBB1_8:
	mov	w1, #2                          // =0x2
	b	.LBB1_3
.LBB1_9:
	mov	w8, #6                          // =0x6
	mov	w0, #1                          // =0x1
	mov	w1, w8
	bl	out
	cmp	w0, #10
	b.ne	.LBB1_12
// %bb.10:
	ldr	w8, [x19, :lo12:ran]
	cmp	w8, #2
	b.ne	.LBB1_12
// %bb.11:
	mov	x0, xzr
	mov	w8, #135                        // =0x87
	mov	w9, #8                          // =0x8
	stur	xzr, [x29, #-8]
	sub	x2, x29, #8
                                        // kill: def $x8 killed $w8
	mov	w3, w9
	mov	x1, xzr
	//APP
	svc	#0
	//NO_APP
	ldur	x8, [x29, #-8]
	cbz	x8, .LBB1_13
.LBB1_12:
	mov	w1, #4                          // =0x4
	b	.LBB1_3
.LBB1_13:
	mov	w8, #7                          // =0x7
	mov	w0, wzr
	mov	w1, w8
	bl	out
	cmp	w0, #10
	b.ne	.LBB1_19
// %bb.14:
	ldr	w8, [x19, :lo12:ran]
	cmp	w8, #3
	b.ne	.LBB1_19
// %bb.15:
	mov	x0, xzr
	mov	w8, #135                        // =0x87
	mov	w9, #8                          // =0x8
	stur	xzr, [x29, #-8]
	sub	x2, x29, #8
                                        // kill: def $x8 killed $w8
	mov	w3, w9
	mov	x1, xzr
	//APP
	svc	#0
	//NO_APP
	ldur	x8, [x29, #-8]
	cmp	x8, #512
	b.ne	.LBB1_20
// %bb.16:
	mov	w10, #2                         // =0x2
	mov	w8, #135                        // =0x87
	mov	x2, xzr
	mov	w0, w10
	mov	x1, sp
                                        // kill: def $x8 killed $w8
	mov	w3, w9
	//APP
	svc	#0
	//NO_APP
	cbnz	x0, .LBB1_18
// %bb.17:
	mov	w8, #135                        // =0x87
	stur	xzr, [x29, #-8]
	sub	x2, x29, #8
                                        // kill: def $x8 killed $w8
	mov	w3, w9
	mov	x1, xzr
	//APP
	svc	#0
	//NO_APP
	ldur	x8, [x29, #-8]
	cbz	x8, .LBB1_21
.LBB1_18:
	mov	w1, #7                          // =0x7
	b	.LBB1_3
.LBB1_19:
	mov	w1, #5                          // =0x5
	b	.LBB1_3
.LBB1_20:
	mov	w1, #6                          // =0x6
	b	.LBB1_3
.LBB1_21:
	mov	w0, #12                         // =0xc
	bl	self
	adrp	x20, second
	ldr	w8, [x20, :lo12:second]
	cmp	w8, #1
	b.ne	.LBB1_24
// %bb.22:
	mov	w10, #2                         // =0x2
	mov	w8, #135                        // =0x87
	mov	w9, #8                          // =0x8
	mov	w0, w10
	mov	x2, xzr
	add	x1, sp, #8
                                        // kill: def $x8 killed $w8
	mov	w3, w9
	//APP
	svc	#0
	//NO_APP
	cbz	x0, .LBB1_25
// %bb.23:
	mov	w1, #9                          // =0x9
	b	.LBB1_3
.LBB1_24:
	mov	w1, #8                          // =0x8
	b	.LBB1_3
.LBB1_25:
	mov	w0, #10                         // =0xa
	bl	self
	mov	w0, #12                         // =0xc
	bl	self
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	w1, #1                          // =0x1
	bl	sigsetjmp
	cmp	w0, #10
	b.eq	.LBB1_28
// %bb.26:
	cbnz	w0, .LBB1_33
// %bb.27:
	mov	w10, #2                         // =0x2
	mov	w8, #135                        // =0x87
	mov	w9, #8                          // =0x8
	mov	w0, w10
	mov	x2, xzr
	mov	x1, sp
                                        // kill: def $x8 killed $w8
	mov	w3, w9
	//APP
	svc	#0
	//NO_APP
	mov	w1, #10                         // =0xa
	b	.LBB1_3
.LBB1_28:
	ldr	w8, [x19, :lo12:ran]
	cmp	w8, #4
	b.ne	.LBB1_33
// %bb.29:
	ldr	w8, [x20, :lo12:second]
	cmp	w8, #2
	b.ne	.LBB1_33
// %bb.30:
	mov	x0, xzr
	mov	w8, #135                        // =0x87
	mov	w9, #8                          // =0x8
	stur	xzr, [x29, #-8]
	sub	x2, x29, #8
                                        // kill: def $x8 killed $w8
	mov	w3, w9
	mov	x1, xzr
	//APP
	svc	#0
	//NO_APP
	ldur	x8, [x29, #-8]
	ldr	x9, [sp, #8]
	cmp	x8, x9
	b.ne	.LBB1_33
// %bb.31:
	adrp	x8, on_usr2
	add	x8, x8, :lo12:on_usr2
	mov	w11, #10                        // =0xa
	str	x8, [sp, #48]
	adrp	x8, on_usr1
	add	x8, x8, :lo12:on_usr1
	mov	w9, #134                        // =0x86
	mov	w10, #8                         // =0x8
	str	x8, [sp, #16]
	mov	w0, w11
	mov	x2, xzr
	mov	w8, w9
	mov	w3, w10
	add	x1, sp, #48
	//APP
	svc	#0
	//NO_APP
	cbz	x0, .LBB1_34
// %bb.32:
	mov	w1, #12                         // =0xc
	b	.LBB1_3
.LBB1_33:
	mov	w1, #11                         // =0xb
	b	.LBB1_3
.LBB1_34:
	mov	w10, #12                        // =0xc
	mov	w8, #134                        // =0x86
	mov	w9, #8                          // =0x8
	add	x1, sp, #16
	mov	w0, w10
	mov	x2, xzr
                                        // kill: def $x8 killed $w8
	mov	w3, w9
	//APP
	svc	#0
	//NO_APP
	mov	w1, w10
	cbnz	x0, .LBB1_3
// %bb.35:
	mov	w0, #10                         // =0xa
	bl	self
	mov	w0, #12                         // =0xc
	bl	self
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	w1, #1                          // =0x1
	bl	sigsetjmp
	cmp	w0, #12
	b.eq	.LBB1_38
// %bb.36:
	cbnz	w0, .LBB1_44
// %bb.37:
	mov	w10, #2                         // =0x2
	mov	w8, #135                        // =0x87
	mov	w9, #8                          // =0x8
	mov	w0, w10
	mov	x2, xzr
	mov	x1, sp
                                        // kill: def $x8 killed $w8
	mov	w3, w9
	//APP
	svc	#0
	//NO_APP
	mov	w1, #13                         // =0xd
	b	.LBB1_3
.LBB1_38:
	ldr	w8, [x19, :lo12:ran]
	cmp	w8, #5
	b.ne	.LBB1_44
// %bb.39:
	ldr	w8, [x20, :lo12:second]
	cmp	w8, #2
	b.ne	.LBB1_44
// %bb.40:
	mov	x0, xzr
	mov	w8, #135                        // =0x87
	mov	w9, #8                          // =0x8
	stur	xzr, [x29, #-8]
	sub	x2, x29, #8
                                        // kill: def $x8 killed $w8
	mov	w3, w9
	mov	x1, xzr
	//APP
	svc	#0
	//NO_APP
	ldur	x8, [x29, #-8]
	ldr	x9, [sp, #8]
	cmp	x8, x9
	b.ne	.LBB1_44
// %bb.41:
	mov	w10, #2                         // =0x2
	mov	w8, #135                        // =0x87
	mov	w9, #8                          // =0x8
	mov	w0, w10
	mov	x2, xzr
	mov	x1, sp
                                        // kill: def $x8 killed $w8
	mov	w3, w9
	//APP
	svc	#0
	//NO_APP
	cbnz	x0, .LBB1_45
// %bb.42:
	ldr	w8, [x20, :lo12:second]
	cmp	w8, #2
	b.ne	.LBB1_45
// %bb.43:
	mov	w0, #10                         // =0xa
	bl	self
	ldr	w9, [x20, :lo12:second]
	cmp	w9, #3
	mov	w9, #16                         // =0x10
	csel	w1, wzr, w9, eq
	b	.LBB1_3
.LBB1_44:
	mov	w1, #14                         // =0xe
	b	.LBB1_3
.LBB1_45:
	mov	w1, #15                         // =0xf
	b	.LBB1_3
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        // -- End function
	.p2align	2                               // -- Begin function on_usr1
	.type	on_usr1,@function
on_usr1:                                // @on_usr1
// %bb.0:
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x29, sp
	bl	leave
.Lfunc_end2:
	.size	on_usr1, .Lfunc_end2-on_usr1
                                        // -- End function
	.p2align	2                               // -- Begin function on_usr2
	.type	on_usr2,@function
on_usr2:                                // @on_usr2
// %bb.0:
	adrp	x8, second
	ldr	w9, [x8, :lo12:second]
	add	w9, w9, #1
	str	w9, [x8, :lo12:second]
	ret
.Lfunc_end3:
	.size	on_usr2, .Lfunc_end3-on_usr2
                                        // -- End function
	.p2align	2                               // -- Begin function out
	.type	out,@function
out:                                    // @out
// %bb.0:
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x20, x19, [sp, #16]             // 16-byte Folded Spill
	add	x19, x1, x1, lsl #1
	mov	w8, w0
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	w1, w8
	mov	x20, x19
	mov	x29, sp
	//APP
	//NO_APP
	bl	sigsetjmp
	cbz	w0, .LBB4_2
// %bb.1:
	cmp	x20, x19
	mov	w8, #-2                         // =0xfffffffe
	csel	w0, w0, w8, eq
	b	.LBB4_3
.LBB4_2:
	mov	w0, #10                         // =0xa
	bl	self
	mov	w0, #-1                         // =0xffffffff
.LBB4_3:
	ldp	x20, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	ret
.Lfunc_end4:
	.size	out, .Lfunc_end4-out
                                        // -- End function
	.p2align	2                               // -- Begin function self
	.type	self,@function
self:                                   // @self
// %bb.0:
	mov	w9, w0
	mov	x0, xzr
	mov	x1, xzr
	mov	x2, xzr
	mov	x3, xzr
	mov	w8, #172                        // =0xac
	//APP
	svc	#0
	//NO_APP
	mov	w1, w9
	mov	w8, #129                        // =0x81
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	ret
.Lfunc_end5:
	.size	self, .Lfunc_end5-self
                                        // -- End function
	.p2align	2                               // -- Begin function leave
	.type	leave,@function
leave:                                  // @leave
// %bb.0:
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	adrp	x8, ran
	mov	w1, w0
	adrp	x0, A
	add	x0, x0, :lo12:A
	ldr	w9, [x8, :lo12:ran]
	mov	x29, sp
	add	w9, w9, #1
	str	w9, [x8, :lo12:ran]
	bl	longjmp
.Lfunc_end6:
	.size	leave, .Lfunc_end6-leave
                                        // -- End function
	.type	.L__const.main.a,@object        // @__const.main.a
	.section	.rodata,"a",@progbits
	.p2align	3, 0x0
.L__const.main.a:
	.xword	on_usr1
	.xword	67108864                        // 0x4000000
	.xword	restorer
	.xword	0                               // 0x0
	.size	.L__const.main.a, 32

	.type	.L__const.main.b,@object        // @__const.main.b
	.p2align	3, 0x0
.L__const.main.b:
	.xword	on_usr2
	.xword	67108864                        // 0x4000000
	.xword	restorer
	.xword	0                               // 0x0
	.size	.L__const.main.b, 32

	.type	ran,@object                     // @ran
	.local	ran
	.comm	ran,4,4
	.type	second,@object                  // @second
	.local	second
	.comm	second,4,4
	.type	A,@object                       // @A
	.local	A
	.comm	A,400,8
