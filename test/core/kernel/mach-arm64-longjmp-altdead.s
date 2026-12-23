# mach-longjmp.c's PART 9 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): the same array, and a jump to a landing that a handler left behind there: the core names it
# exit: 3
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
	mov	w0, wzr
	b	both
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        // -- End function
	.p2align	2                               // -- Begin function both
	.type	both,@function
both:                                   // @both
// %bb.0:
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x29, sp
	sub	sp, sp, #64
	mov	w8, #16                         // =0x10
	cmp	w0, #0
	mov	w9, #65536                      // =0x10000
                                        // kill: def $x8 killed $w8
                                        // kill: def $x9 killed $w9
	csel	x8, x9, x8, eq
	mov	x9, sp
	//APP
	//NO_APP
	add	x8, x8, #15
	and	x8, x8, #0xfffffffffffffff0
	sub	x8, x9, x8
	mov	sp, x8
	cbz	w0, .LBB2_3
// %bb.1:
	adrp	x0, A
	add	x0, x0, :lo12:A
	bl	setjmp
	cbz	w0, .LBB2_6
// %bb.2:
	mov	w9, #3                          // =0x3
	mov	w8, #94                         // =0x5e
	mov	x1, xzr
	mov	w0, w9
                                        // kill: def $x8 killed $w8
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	mov	w0, #4                          // =0x4
	b	.LBB2_6
.LBB2_3:
	adrp	x10, .L__const.both.a
	add	x10, x10, :lo12:.L__const.both.a
	stp	x8, xzr, [x29, #-56]
	ldp	q0, q1, [x10]
	mov	w8, #65536                      // =0x10000
	mov	w11, #10                        // =0xa
	mov	w12, w8
	mov	w9, #134                        // =0x86
	mov	w10, #8                         // =0x8
	mov	w0, w11
	stur	x12, [x29, #-40]
	stp	q0, q1, [x29, #-32]
	mov	x2, xzr
	mov	w8, w9
	mov	w3, w10
	sub	x1, x29, #32
	//APP
	svc	#0
	//NO_APP
	cbnz	x0, .LBB2_5
// %bb.4:
	mov	w8, #132                        // =0x84
	sub	x0, x29, #56
	mov	x1, xzr
                                        // kill: def $x8 killed $w8
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	cbz	x0, .LBB2_7
.LBB2_5:
	mov	w0, #1                          // =0x1
.LBB2_6:
	mov	sp, x29
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB2_7:
	mov	w8, #172                        // =0xac
	mov	x2, xzr
	mov	w9, #129                        // =0x81
	mov	w10, #10                        // =0xa
                                        // kill: def $x8 killed $w8
	mov	x1, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	mov	w8, w9
	mov	w1, w10
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	mov	w1, #1                          // =0x1
	adrp	x0, A
	add	x0, x0, :lo12:A
	bl	longjmp
.Lfunc_end2:
	.size	both, .Lfunc_end2-both
                                        // -- End function
	.p2align	2                               // -- Begin function handler
	.type	handler,@function
handler:                                // @handler
// %bb.0:
	mov	w0, #1                          // =0x1
	b	both
.Lfunc_end3:
	.size	handler, .Lfunc_end3-handler
                                        // -- End function
	.type	.L__const.both.a,@object        // @__const.both.a
	.section	.rodata,"a",@progbits
	.p2align	3, 0x0
.L__const.both.a:
	.xword	handler
	.xword	201326596                       // 0xc000004
	.xword	restorer
	.xword	0                               // 0x0
	.size	.L__const.both.a, 32

	.type	A,@object                       // @A
	.local	A
	.comm	A,400,8
