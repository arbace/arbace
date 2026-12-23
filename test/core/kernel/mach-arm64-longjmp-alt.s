# mach-longjmp.c's PART 5 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): a stack of the handlers' own (sigaltstack), left by a jump and begun at its top again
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
	sub	sp, sp, #176
	adrp	x8, .L__const.main.a
	add	x8, x8, :lo12:.L__const.main.a
	stp	x29, x30, [sp, #128]            // 16-byte Folded Spill
	ldp	q0, q1, [x8]
	add	x29, sp, #128
	adrp	x8, .L__const.main.b
	add	x8, x8, :lo12:.L__const.main.b
	str	x21, [sp, #144]                 // 8-byte Spill
	stp	x20, x19, [sp, #160]            // 16-byte Folded Spill
	mov	x0, xzr
	add	x1, sp, #8
	stp	q0, q1, [x29, #-32]
	ldp	q0, q1, [x8]
	adrp	x8, .L__const.main.s
	add	x8, x8, :lo12:.L__const.main.s
	mov	x2, xzr
	ldr	q2, [x8]
	ldr	x8, [x8, #16]
	mov	x3, xzr
	stp	q0, q1, [sp, #64]
	str	q2, [sp, #32]
	str	x8, [sp, #48]
	mov	w8, #132                        // =0x84
	//APP
	svc	#0
	//NO_APP
	mov	x8, x0
	mov	w0, #1                          // =0x1
	cbnz	x8, .LBB1_14
// %bb.1:
	ldr	w8, [sp, #16]
	cmp	w8, #2
	b.ne	.LBB1_14
// %bb.2:
	ldr	x8, [sp, #8]
	cbnz	x8, .LBB1_14
// %bb.3:
	ldr	x8, [sp, #24]
	cbnz	x8, .LBB1_14
// %bb.4:
	mov	w8, #100                        // =0x64
	add	x0, sp, #32
	mov	x1, xzr
	str	x8, [sp, #48]
	mov	w8, #132                        // =0x84
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	cmn	x0, #12
	b.ne	.LBB1_11
// %bb.5:
	mov	w8, #65536                      // =0x10000
	mov	w9, #4                          // =0x4
	add	x0, sp, #32
	str	x8, [sp, #48]
	mov	w8, #132                        // =0x84
	mov	x1, xzr
	str	w9, [sp, #40]
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	cmn	x0, #22
	b.ne	.LBB1_12
// %bb.6:
	str	wzr, [sp, #40]
	add	x0, sp, #32
	mov	w8, #132                        // =0x84
	mov	x1, xzr
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	cbnz	x0, .LBB1_13
// %bb.7:
	mov	x2, xzr
	mov	x3, xzr
	add	x1, sp, #8
	mov	w8, #132                        // =0x84
	//APP
	svc	#0
	//NO_APP
	adrp	x21, alt
	add	x21, x21, :lo12:alt
	ldr	x8, [sp, #24]
	ldr	w9, [sp, #16]
	ldr	x10, [sp, #8]
	cmp	x8, #16, lsl #12                // =65536
	ccmp	w9, #0, #0, eq
	ccmp	x10, x21, #0, eq
	ccmp	x0, #0, #0, eq
	b.ne	.LBB1_13
// %bb.8:
	mov	w0, #10                         // =0xa
	sub	x1, x29, #32
	mov	w8, #134                        // =0x86
	mov	x2, xzr
	mov	w3, #8                          // =0x8
	//APP
	svc	#0
	//NO_APP
	cbnz	x0, .LBB1_10
// %bb.9:
	mov	w0, #12                         // =0xc
	add	x1, sp, #64
	mov	w8, #134                        // =0x86
	mov	x2, xzr
	mov	w3, #8                          // =0x8
	//APP
	svc	#0
	//NO_APP
	cbz	x0, .LBB1_15
.LBB1_10:
	mov	w0, #5                          // =0x5
	b	.LBB1_14
.LBB1_11:
	mov	w0, #2                          // =0x2
	b	.LBB1_14
.LBB1_12:
	mov	w0, #3                          // =0x3
	b	.LBB1_14
.LBB1_13:
	mov	w0, #4                          // =0x4
.LBB1_14:
	ldp	x20, x19, [sp, #160]            // 16-byte Folded Reload
	ldr	x21, [sp, #144]                 // 8-byte Reload
	ldp	x29, x30, [sp, #128]            // 16-byte Folded Reload
	add	sp, sp, #176
	ret
.LBB1_15:
	mov	w0, #10                         // =0xa
	bl	self
	adrp	x19, where
	ldr	x20, [x19, :lo12:where]
	ldr	x8, [x19, :lo12:where]
	cmp	x8, x21
	b.lo	.LBB1_18
// %bb.16:
	ldr	x8, [x19, :lo12:where]
	adrp	x9, alt
	add	x9, x9, :lo12:alt
	adrp	x11, seen
	add	x11, x11, :lo12:seen
	add	x10, x9, #16, lsl #12           // =65536
	ldr	x12, [x11]
	cmp	x8, x10
	ldr	w8, [x11, #8]
	ccmp	x12, x9, #0, lo
	ccmp	w8, #1, #0, eq
	b.ne	.LBB1_18
// %bb.17:
	adrp	x8, set
	ldr	x8, [x8, :lo12:set]
	cmn	x8, #1
	b.eq	.LBB1_19
.LBB1_18:
	mov	w0, #6                          // =0x6
	b	.LBB1_14
.LBB1_19:
	adrp	x8, held.2
	adrp	x9, held.0
	adrp	x10, held.1
	ldr	x8, [x8, :lo12:held.2]
	ldr	x9, [x9, :lo12:held.0]
	ldr	w10, [x10, :lo12:held.1]
	cmp	x8, #16, lsl #12                // =65536
	adrp	x8, alt
	add	x8, x8, :lo12:alt
	ccmp	x9, x8, #0, eq
	ccmp	w10, #0, #0, eq
	b.ne	.LBB1_23
// %bb.20:
	adrp	x21, jumps
	mov	w8, #1                          // =0x1
	str	x8, [x21, :lo12:jumps]
	bl	leave
	cmp	w0, #10
	b.ne	.LBB1_22
// %bb.21:
	ldr	x8, [x19, :lo12:where]
	cmp	x8, x20
	b.eq	.LBB1_24
.LBB1_22:
	mov	w0, #8                          // =0x8
	b	.LBB1_14
.LBB1_23:
	mov	w0, #7                          // =0x7
	b	.LBB1_14
.LBB1_24:
	mov	x0, xzr
	add	x1, sp, #8
	mov	w8, #132                        // =0x84
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	mov	x8, x0
	mov	w0, #9                          // =0x9
	cbnz	x8, .LBB1_14
// %bb.25:
	ldr	w8, [sp, #16]
	cbnz	w8, .LBB1_14
// %bb.26:
	bl	leave
	cmp	w0, #10
	b.ne	.LBB1_28
// %bb.27:
	ldr	x8, [x19, :lo12:where]
	cmp	x8, x20
	b.eq	.LBB1_29
.LBB1_28:
	mov	w0, #10                         // =0xa
	b	.LBB1_14
.LBB1_29:
	mov	w0, #12                         // =0xc
	str	xzr, [x21, :lo12:jumps]
	bl	self
	ldr	x9, [x19, :lo12:where]
	adrp	x8, alt
	add	x8, x8, :lo12:alt
	cmp	x9, x8
	b.hs	.LBB1_31
// %bb.30:
	mov	w8, #1                          // =0x1
	b	.LBB1_32
.LBB1_31:
	ldr	x8, [x19, :lo12:where]
	adrp	x9, alt+65536
	add	x9, x9, :lo12:alt+65536
	cmp	x8, x9
	cset	w8, hs
.LBB1_32:
	mov	w0, #11                         // =0xb
	cbz	w8, .LBB1_14
// %bb.33:
	adrp	x20, seen+8
	ldr	w8, [x20, :lo12:seen+8]
	cbnz	w8, .LBB1_14
// %bb.34:
	adrp	x8, set
	ldr	x8, [x8, :lo12:set]
	cbnz	x8, .LBB1_14
// %bb.35:
	mov	w8, #2                          // =0x2
	add	x0, sp, #32
	mov	x1, xzr
	str	w8, [sp, #40]
	mov	w8, #132                        // =0x84
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	cbz	x0, .LBB1_37
// %bb.36:
	mov	w0, #12                         // =0xc
	b	.LBB1_14
.LBB1_37:
	add	x1, sp, #8
	mov	w8, #132                        // =0x84
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	mov	x8, x0
	mov	w0, #12                         // =0xc
	cbnz	x8, .LBB1_14
// %bb.38:
	ldr	w8, [sp, #16]
	cmp	w8, #2
	b.ne	.LBB1_14
// %bb.39:
	mov	w0, #10                         // =0xa
	bl	self
	ldr	x9, [x19, :lo12:where]
	adrp	x8, alt
	add	x8, x8, :lo12:alt
	cmp	x9, x8
	b.hs	.LBB1_41
// %bb.40:
	mov	w8, #1                          // =0x1
	b	.LBB1_42
.LBB1_41:
	ldr	x8, [x19, :lo12:where]
	adrp	x9, alt+65536
	add	x9, x9, :lo12:alt+65536
	cmp	x8, x9
	cset	w8, hs
.LBB1_42:
	ldr	w9, [x20, :lo12:seen+8]
	cmp	w9, #2
	cset	w9, eq
	tst	w8, w9
	mov	w8, #13                         // =0xd
	csel	w0, wzr, w8, ne
	b	.LBB1_14
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        // -- End function
	.p2align	2                               // -- Begin function handler
	.type	handler,@function
handler:                                // @handler
// %bb.0:
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	mov	x29, sp
	adrp	x8, where
	mov	w9, w0
	mov	x0, xzr
	adrp	x11, seen
	add	x11, x11, :lo12:seen
	str	x29, [x8, :lo12:where]
	mov	x10, x2
	mov	x2, xzr
	mov	x3, xzr
	mov	w8, #132                        // =0x84
	mov	x1, x11
	//APP
	svc	#0
	//NO_APP
	mov	w8, #132                        // =0x84
	mov	x1, xzr
	mov	x0, x11
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	adrp	x8, set
	adrp	x11, held.0
	str	x0, [x8, :lo12:set]
	adrp	x13, held.1
	ldp	x8, x12, [x10, #16]
	ldr	x10, [x10, #32]
	str	x8, [x11, :lo12:held.0]
	adrp	x8, held.2
	str	w12, [x13, :lo12:held.1]
	str	x10, [x8, :lo12:held.2]
	adrp	x8, jumps
	ldr	x8, [x8, :lo12:jumps]
	cbnz	x8, .LBB2_2
// %bb.1:
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB2_2:
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	w1, w9
	bl	longjmp
.Lfunc_end2:
	.size	handler, .Lfunc_end2-handler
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
.Lfunc_end3:
	.size	self, .Lfunc_end3-self
                                        // -- End function
	.p2align	2                               // -- Begin function leave
	.type	leave,@function
leave:                                  // @leave
// %bb.0:
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	w1, #1                          // =0x1
	mov	x29, sp
	bl	sigsetjmp
	mov	w1, w0
	cbnz	w0, .LBB4_2
// %bb.1:
	mov	w0, #10                         // =0xa
	bl	self
	mov	w1, #-1                         // =0xffffffff
.LBB4_2:
	mov	w0, w1
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.Lfunc_end4:
	.size	leave, .Lfunc_end4-leave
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

	.type	.L__const.main.b,@object        // @__const.main.b
	.p2align	3, 0x0
.L__const.main.b:
	.xword	handler
	.xword	67108868                        // 0x4000004
	.xword	restorer
	.xword	0                               // 0x0
	.size	.L__const.main.b, 32

	.type	alt,@object                     // @alt
	.local	alt
	.comm	alt,65536,16
	.type	.L__const.main.s,@object        // @__const.main.s
	.p2align	3, 0x0
.L__const.main.s:
	.xword	alt
	.word	0                               // 0x0
	.zero	4
	.xword	65536                           // 0x10000
	.size	.L__const.main.s, 24

	.type	where,@object                   // @where
	.local	where
	.comm	where,8,8
	.type	seen,@object                    // @seen
	.local	seen
	.comm	seen,24,8
	.type	set,@object                     // @set
	.local	set
	.comm	set,8,8
	.type	held.0,@object                  // @held.0
	.local	held.0
	.comm	held.0,8,8
	.type	held.1,@object                  // @held.1
	.local	held.1
	.comm	held.1,4,8
	.type	held.2,@object                  // @held.2
	.local	held.2
	.comm	held.2,8,8
	.type	jumps,@object                   // @jumps
	.local	jumps
	.comm	jumps,8,8
	.type	A,@object                       // @A
	.local	A
	.comm	A,400,8
