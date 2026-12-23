# mach-longjmp.c's PART 6 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): two threads that jump beside one another, each to its own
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
	.type	spawn,@function
spawn:
	mov	x4, x2
	mov	x2, x1
	mov	x1, x0
	mov	x0, #3840                       // =0xf00
	movk	x0, #53, lsl #16
	mov	x3, #0                          // =0x0
	mov	x8, #220                        // =0xdc
	svc	#0
	cbz	w0, .Ltmp0
	ret
.Ltmp0:
	mov	x29, #0                         // =0x0
	bl	thread
	mov	x0, #0                          // =0x0
	mov	x8, #93                         // =0x5d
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
	.globl	thread                          // -- Begin function thread
	.p2align	2
	.type	thread,@function
thread:                                 // @thread
// %bb.0:
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	adrp	x0, B
	add	x0, x0, :lo12:B
	mov	w1, #1                          // =0x1
	mov	x29, sp
	bl	turns
	cbz	w0, .LBB1_2
// %bb.1:
	adrp	x8, sum+4
	mov	w9, #-1000                      // =0xfffffc18
	str	w9, [x8, :lo12:sum+4]
.LBB1_2:
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.Lfunc_end1:
	.size	thread, .Lfunc_end1-thread
                                        // -- End function
	.p2align	2                               // -- Begin function turns
	.type	turns,@function
turns:                                  // @turns
// %bb.0:
	sub	sp, sp, #64
	mov	w9, #1000                       // =0x3e8
	stp	x22, x21, [sp, #32]             // 16-byte Folded Spill
	mul	w9, w1, w9
	stp	x29, x30, [sp, #16]             // 16-byte Folded Spill
	add	x29, sp, #16
	stp	x20, x19, [sp, #48]             // 16-byte Folded Spill
	mov	w20, w1
	mov	x19, x0
	stur	wzr, [x29, #-4]
	mov	w22, w9
	mov	x21, x22
	//APP
	//NO_APP
	bl	setjmp
	cbz	w0, .LBB2_3
// %bb.1:
	mov	w8, #100                        // =0x64
	ldur	w9, [x29, #-4]
	cmp	x21, x22
	madd	w8, w20, w8, w9
	ccmp	w0, w8, #0, eq
	b.ne	.LBB2_6
// %bb.2:
	adrp	x8, sum
	add	x8, x8, :lo12:sum
	ldr	w9, [x8, w20, uxtw #2]
	add	w9, w9, #1
	str	w9, [x8, w20, uxtw #2]
.LBB2_3:
	ldur	w8, [x29, #-4]
	add	w9, w8, #1
	cmp	w8, #39
	stur	w9, [x29, #-4]
	b.gt	.LBB2_5
// %bb.4:
	mov	x0, xzr
	mov	w8, #124                        // =0x7c
	mov	w9, #26215                      // =0x6667
                                        // kill: def $x8 killed $w8
	mov	x1, xzr
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	movk	w9, #26214, lsl #16
	ldursw	x8, [x29, #-4]
	mov	w0, w9
	ldur	w11, [x29, #-4]
                                        // kill: def $w8 killed $w8 killed $x8
	smull	x9, w8, w0
	mov	x0, x19
	asr	x10, x9, #33
                                        // kill: def $x10 killed $w10 killed $x10
	add	x9, x10, x9, lsr #63
                                        // kill: def $w9 killed $w9 killed $x9
	mov	w10, #100                       // =0x64
	add	w9, w9, w9, lsl #2
	madd	w2, w20, w10, w11
	sub	w1, w8, w9
	bl	deep
.LBB2_5:
	mov	w0, wzr
	b	.LBB2_7
.LBB2_6:
	mov	w0, #-1                         // =0xffffffff
.LBB2_7:
	ldp	x20, x19, [sp, #48]             // 16-byte Folded Reload
	ldp	x22, x21, [sp, #32]             // 16-byte Folded Reload
	ldp	x29, x30, [sp, #16]             // 16-byte Folded Reload
	add	sp, sp, #64
	ret
.Lfunc_end2:
	.size	turns, .Lfunc_end2-turns
                                        // -- End function
	.globl	main                            // -- Begin function main
	.p2align	2
	.type	main,@function
main:                                   // @main
// %bb.0:
	stp	x29, x30, [sp, #-32]!           // 16-byte Folded Spill
	adrp	x1, tid
	add	x1, x1, :lo12:tid
	str	x19, [sp, #16]                  // 8-byte Spill
	mov	w19, #1                         // =0x1
	adrp	x0, stack+65536
	add	x0, x0, :lo12:stack+65536
	mov	x2, x1
	mov	x29, sp
	str	w19, [x1]
	bl	spawn
	tbnz	w0, #31, .LBB3_9
// %bb.1:
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	w1, wzr
	bl	turns
	cbz	w0, .LBB3_3
// %bb.2:
	mov	w19, #2                         // =0x2
	b	.LBB3_9
.LBB3_3:
	adrp	x9, tid
	ldr	w8, [x9, :lo12:tid]
	cbz	w8, .LBB3_6
// %bb.4:
	mov	x1, xzr
	mov	x2, xzr
	mov	x3, xzr
.LBB3_5:                                // =>This Inner Loop Header: Depth=1
	mov	x0, xzr
	mov	w8, #124                        // =0x7c
	//APP
	svc	#0
	//NO_APP
	ldr	w8, [x9, :lo12:tid]
	cbnz	w8, .LBB3_5
.LBB3_6:
	adrp	x8, sum
	ldr	w8, [x8, :lo12:sum]
	cmp	w8, #40
	b.ne	.LBB3_8
// %bb.7:
	adrp	x8, sum+4
	ldr	w8, [x8, :lo12:sum+4]
	cmp	w8, #40
	mov	w8, #4                          // =0x4
	csel	w19, wzr, w8, eq
	b	.LBB3_9
.LBB3_8:
	mov	w19, #3                         // =0x3
.LBB3_9:
	mov	w0, w19
	ldr	x19, [sp, #16]                  // 8-byte Reload
	ldp	x29, x30, [sp], #32             // 16-byte Folded Reload
	ret
.Lfunc_end3:
	.size	main, .Lfunc_end3-main
                                        // -- End function
	.p2align	2                               // -- Begin function deep
	.type	deep,@function
deep:                                   // @deep
// %bb.0:
	sub	sp, sp, #48
	mov	w8, #21846                      // =0x5556
                                        // kill: def $w1 killed $w1 def $x1
	add	x10, sp, #8
	stp	x29, x30, [sp, #32]             // 16-byte Folded Spill
	movk	w8, #21845, lsl #16
	add	x29, sp, #32
	smull	x8, w1, w8
	lsr	x9, x8, #32
	add	x8, x9, x8, lsr #63
	sxtw	x9, w1
	add	w8, w8, w8, lsl #1
	sub	w8, w1, w8
	str	x9, [x10, w8, sxtw #3]
	cbz	w1, .LBB4_2
// %bb.1:
	sub	w1, w1, #1
	bl	deep
	adrp	x8, sum
	mov	w9, #-1                         // =0xffffffff
	str	w9, [x8, :lo12:sum]
	ldr	x8, [sp, #8]
	add	x8, x8, #1
	str	x8, [sp, #8]
	ldp	x29, x30, [sp, #32]             // 16-byte Folded Reload
	add	sp, sp, #48
	ret
.LBB4_2:
	mov	x9, x0
	mov	x0, xzr
	mov	w8, #124                        // =0x7c
	mov	x1, xzr
	mov	w10, w2
	mov	x2, xzr
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	mov	w1, w10
	mov	x0, x9
	bl	longjmp
.Lfunc_end4:
	.size	deep, .Lfunc_end4-deep
                                        // -- End function
	.type	B,@object                       // @B
	.local	B
	.comm	B,400,8
	.type	sum,@object                     // @sum
	.local	sum
	.comm	sum,8,4
	.type	tid,@object                     // @tid
	.local	tid
	.comm	tid,4,4
	.type	stack,@object                   // @stack
	.local	stack
	.comm	stack,65536,16
	.type	A,@object                       // @A
	.local	A
	.comm	A,400,8
