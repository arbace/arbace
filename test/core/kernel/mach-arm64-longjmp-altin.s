# mach-longjmp.c's PART 8 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): the handlers' stack an array of main's frame, one function's activations on both stacks, a jump from the one to the other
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
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	stp	x28, x19, [sp, #16]             // 16-byte Folded Spill
	mov	x29, sp
	sub	sp, sp, #16, lsl #12            // =65536
	sub	sp, sp, #64
	adrp	x8, .L__const.main.a
	add	x8, x8, :lo12:.L__const.main.a
	add	x9, sp, #64
	ldp	q0, q1, [x8]
	mov	w8, #65536                      // =0x10000
	stp	x9, xzr, [sp, #8]
	mov	w0, #10                         // =0xa
	add	x1, sp, #32
	str	x8, [sp, #24]
	mov	w8, #134                        // =0x86
	mov	x2, xzr
	stp	q0, q1, [sp, #32]
	mov	w3, #8                          // =0x8
	str	xzr, [sp]
	//APP
	svc	#0
	//NO_APP
	cbnz	x0, .LBB1_2
// %bb.1:
	add	x0, sp, #8
	mov	w8, #132                        // =0x84
	mov	x1, xzr
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	cbz	x0, .LBB1_4
.LBB1_2:
	mov	w0, #1                          // =0x1
.LBB1_3:
                                        // kill: def $w0 killed $w0 killed $x0
	add	sp, sp, #16, lsl #12            // =65536
	add	sp, sp, #64
	ldp	x28, x19, [sp, #16]             // 16-byte Folded Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	ret
.LBB1_4:
	mov	w0, #5                          // =0x5
	mov	w1, wzr
	bl	plain
	cmp	w0, #4
	b.ne	.LBB1_8
// %bb.5:
	adrp	x19, stayed
	ldr	w8, [x19, :lo12:stayed]
	cmp	w8, #6
	b.ne	.LBB1_9
// %bb.6:
	mov	w0, #2                          // =0x2
	mov	x1, sp
	mov	w8, #135                        // =0x87
	mov	x2, xzr
	mov	w3, #8                          // =0x8
	//APP
	svc	#0
	//NO_APP
	cbz	x0, .LBB1_10
// %bb.7:
	mov	w0, #4                          // =0x4
	b	.LBB1_3
.LBB1_8:
	mov	w0, #2                          // =0x2
	b	.LBB1_3
.LBB1_9:
	mov	w0, #3                          // =0x3
	b	.LBB1_3
.LBB1_10:
	adrp	x8, saves
	mov	w9, #1                          // =0x1
	mov	w0, #5                          // =0x5
	mov	w1, wzr
	str	w9, [x8, :lo12:saves]
	str	wzr, [x19, :lo12:stayed]
	bl	masked
	mov	w8, w0
	mov	w0, #5                          // =0x5
	cmp	w8, #5
	b.ne	.LBB1_3
// %bb.11:
	ldr	w8, [x19, :lo12:stayed]
	cmp	w8, #6
	b.ne	.LBB1_13
// %bb.12:
	mov	w0, #6                          // =0x6
	mov	w1, wzr
	bl	masked
	mov	w8, #7                          // =0x7
	cmp	w0, #5
	csel	w0, wzr, w8, eq
	b	.LBB1_3
.LBB1_13:
	mov	w0, #6                          // =0x6
	b	.LBB1_3
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        // -- End function
	.p2align	2                               // -- Begin function handler
	.type	handler,@function
handler:                                // @handler
// %bb.0:
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x29, sp
	bl	inner
	adrp	x8, stayed
	str	w0, [x8, :lo12:stayed]
	adrp	x8, saves
	ldr	w8, [x8, :lo12:saves]
	cbz	w8, .LBB2_2
// %bb.1:
	mov	w0, #8                          // =0x8
	mov	w1, #1                          // =0x1
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	b	masked
.LBB2_2:
	mov	w0, #8                          // =0x8
	mov	w1, #1                          // =0x1
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	b	plain
.Lfunc_end2:
	.size	handler, .Lfunc_end2-handler
                                        // -- End function
	.p2align	2                               // -- Begin function plain
	.type	plain,@function
plain:                                  // @plain
// %bb.0:
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	mov	w8, #11                         // =0xb
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	cmp	w1, #0
                                        // kill: def $x8 killed $w8
	mul	x20, x0, x8
	adrp	x9, A
	add	x9, x9, :lo12:A
	adrp	x8, B
	add	x8, x8, :lo12:B
	str	x21, [sp, #16]                  // 8-byte Spill
	csel	x0, x9, x8, eq
	mov	x29, sp
	mov	w19, w1
	mov	x21, x20
	//APP
	//NO_APP
	bl	setjmp
	cbz	w0, .LBB3_2
// %bb.1:
	cmp	x21, x20
	mov	w8, #-2                         // =0xfffffffe
	csel	w0, w0, w8, eq
	b	.LBB3_4
.LBB3_2:
	cbnz	w19, .LBB3_5
// %bb.3:
	bl	self
	mov	w0, #-1                         // =0xffffffff
.LBB3_4:
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldr	x21, [sp, #16]                  // 8-byte Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	ret
.LBB3_5:
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	w1, #4                          // =0x4
	bl	longjmp
.Lfunc_end3:
	.size	plain, .Lfunc_end3-plain
                                        // -- End function
	.p2align	2                               // -- Begin function masked
	.type	masked,@function
masked:                                 // @masked
// %bb.0:
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	mov	w8, #13                         // =0xd
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	cmp	w1, #0
                                        // kill: def $x8 killed $w8
	mul	x20, x0, x8
	adrp	x9, A
	add	x9, x9, :lo12:A
	adrp	x8, B
	add	x8, x8, :lo12:B
	str	x21, [sp, #16]                  // 8-byte Spill
	mov	w19, w1
	csel	x0, x9, x8, eq
	mov	w1, #1                          // =0x1
	mov	x29, sp
	mov	x21, x20
	//APP
	//NO_APP
	bl	sigsetjmp
	cbz	w0, .LBB4_2
// %bb.1:
	cmp	x21, x20
	mov	w8, #-2                         // =0xfffffffe
	csel	w0, w0, w8, eq
	b	.LBB4_4
.LBB4_2:
	cbnz	w19, .LBB4_5
// %bb.3:
	bl	self
	mov	w0, #-1                         // =0xffffffff
.LBB4_4:
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldr	x21, [sp, #16]                  // 8-byte Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	ret
.LBB4_5:
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	w1, #5                          // =0x5
	bl	longjmp
.Lfunc_end4:
	.size	masked, .Lfunc_end4-masked
                                        // -- End function
	.p2align	2                               // -- Begin function inner
	.type	inner,@function
inner:                                  // @inner
// %bb.0:
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	mov	w8, #21                         // =0x15
	str	x19, [sp, #16]                  // 8-byte Spill
	adrp	x0, B
	add	x0, x0, :lo12:B
	mov	w19, w8
	mov	x29, sp
	//APP
	//NO_APP
	bl	setjmp
	cbz	w0, .LBB5_2
// %bb.1:
	cmp	x19, #21
	mov	w8, #-2                         // =0xfffffffe
	ldr	x19, [sp, #16]                  // 8-byte Reload
	csel	w0, w0, w8, eq
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	ret
.LBB5_2:
	adrp	x0, B
	add	x0, x0, :lo12:B
	mov	w1, #6                          // =0x6
	bl	longjmp
.Lfunc_end5:
	.size	inner, .Lfunc_end5-inner
                                        // -- End function
	.p2align	2                               // -- Begin function self
	.type	self,@function
self:                                   // @self
// %bb.0:
	mov	x0, xzr
	mov	w8, #172                        // =0xac
	mov	x1, xzr
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	mov	w8, #129                        // =0x81
	mov	w1, #10                         // =0xa
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	ret
.Lfunc_end6:
	.size	self, .Lfunc_end6-self
                                        // -- End function
	.type	.L__const.main.a,@object        // @__const.main.a
	.section	.rodata,"a",@progbits
	.p2align	3, 0x0
.L__const.main.a:
	.xword	handler
	.xword	201326596                       // 0xc000004
	.xword	restorer
	.xword	0                               // 0x0
	.size	.L__const.main.a, 32

	.type	stayed,@object                  // @stayed
	.local	stayed
	.comm	stayed,4,4
	.type	saves,@object                   // @saves
	.local	saves
	.comm	saves,4,4
	.type	B,@object                       // @B
	.local	B
	.comm	B,400,8
	.type	A,@object                       // @A
	.local	A
	.comm	A,400,8
