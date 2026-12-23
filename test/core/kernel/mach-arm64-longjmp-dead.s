# mach-longjmp.c's PART 2 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): a jump into a frame that is gone, which C leaves undefined (the amd64 processor runs on and ends with 3): the core names it
# exit: 3
# stdout: "ok\n"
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
	mov	x29, sp
	bl	gone
	cbz	w0, .LBB1_2
// %bb.1:
	mov	w0, #1                          // =0x1
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.LBB1_2:
	mov	w0, #1                          // =0x1
	adrp	x1, .L.str
	add	x1, x1, :lo12:.L.str
	mov	w8, #64                         // =0x40
	mov	w2, #3                          // =0x3
	mov	x3, xzr
	//APP
	svc	#0
	//NO_APP
	mov	w0, #2                          // =0x2
	//APP
	//NO_APP
	bl	other
	add	w0, w0, #2
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        // -- End function
	.p2align	2                               // -- Begin function gone
	.type	gone,@function
gone:                                   // @gone
// %bb.0:
	stp	x29, x30, [sp, #-16]!           // 16-byte Folded Spill
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	x29, sp
	bl	setjmp
	ldp	x29, x30, [sp], #16             // 16-byte Folded Reload
	ret
.Lfunc_end2:
	.size	gone, .Lfunc_end2-gone
                                        // -- End function
	.p2align	2                               // -- Begin function other
	.type	other,@function
other:                                  // @other
// %bb.0:
	sub	sp, sp, #80
	mov	x8, sp
	and	x9, x0, #0x7
	stp	x29, x30, [sp, #64]             // 16-byte Folded Spill
	str	x0, [x8, x9, lsl #3]
	add	x29, sp, #64
	ldr	x8, [x8, x9, lsl #3]
	cmp	x8, #2
	b.eq	.LBB3_2
// %bb.1:
	ldr	x0, [sp]
	ldp	x29, x30, [sp, #64]             // 16-byte Folded Reload
                                        // kill: def $w0 killed $w0 killed $x0
	add	sp, sp, #80
	ret
.LBB3_2:
	adrp	x0, A
	add	x0, x0, :lo12:A
	mov	w1, #1                          // =0x1
	bl	longjmp
.Lfunc_end3:
	.size	other, .Lfunc_end3-other
                                        // -- End function
	.type	.L.str,@object                  // @.str
	.section	.rodata.str1.1,"aMS",@progbits,1
.L.str:
	.asciz	"ok\n"
	.size	.L.str, 4

	.type	A,@object                       // @A
	.local	A
	.comm	A,400,8
