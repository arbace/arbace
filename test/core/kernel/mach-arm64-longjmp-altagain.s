# mach-longjmp.c's PART 10 as clang 23.1.5 -O2 compiles it (bin/lib/core/mach-longjmp-rows; doc/core/SPEC.md §44.14): one setjmp call that filled two buffers in one activation at two stack pointers, and a jump by the older: a limit, which the core names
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
	sub	sp, sp, #80
	adrp	x8, .L__const.main.a
	add	x8, x8, :lo12:.L__const.main.a
	stp	x29, x30, [sp, #64]             // 16-byte Folded Spill
	ldp	q0, q1, [x8]
	adrp	x8, .L__const.main.s
	add	x8, x8, :lo12:.L__const.main.s
	mov	w0, #10                         // =0xa
	add	x29, sp, #64
	ldr	q2, [x8]
	ldr	x8, [x8, #16]
	add	x1, sp, #32
	stp	q0, q1, [sp, #32]
	mov	x2, xzr
	mov	w3, #8                          // =0x8
	str	q2, [sp]
	str	x8, [sp, #16]
	mov	w8, #134                        // =0x86
	//APP
	svc	#0
	//NO_APP
	cbnz	x0, .LBB1_2
// %bb.1:
	mov	x0, sp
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
	ldp	x29, x30, [sp, #64]             // 16-byte Folded Reload
	add	sp, sp, #80
	ret
.LBB1_4:
	bl	twice
	adrp	x8, main.two+48
	add	x8, x8, :lo12:main.two+48
	ldr	x9, [x8]
	ldr	x8, [x8, #400]
	cmp	x9, x8
	b.ne	.LBB1_8
// %bb.5:
	adrp	x8, main.two+96
	add	x8, x8, :lo12:main.two+96
	ldr	x9, [x8]
	ldr	x8, [x8, #400]
	cmp	x9, x8
	b.ne	.LBB1_8
// %bb.6:
	adrp	x8, main.two+104
	add	x8, x8, :lo12:main.two+104
	ldr	x9, [x8]
	ldr	x8, [x8, #400]
	cmp	x9, x8
	b.ne	.LBB1_8
// %bb.7:
	mov	w0, #7                          // =0x7
	b	.LBB1_3
.LBB1_8:
	cmp	w0, #5
	mov	w8, #8                          // =0x8
	csel	w0, wzr, w8, eq
	b	.LBB1_3
.Lfunc_end1:
	.size	main, .Lfunc_end1-main
                                        // -- End function
	.p2align	2                               // -- Begin function handler
	.type	handler,@function
handler:                                // @handler
// %bb.0:
	ret
.Lfunc_end2:
	.size	handler, .Lfunc_end2-handler
                                        // -- End function
	.p2align	2                               // -- Begin function twice
	.type	twice,@function
twice:                                  // @twice
// %bb.0:
	stp	x29, x30, [sp, #-48]!           // 16-byte Folded Spill
	mov	w10, #400                       // =0x190
	mov	w9, #64                         // =0x40
	str	x21, [sp, #16]                  // 8-byte Spill
	mov	w0, w10
	stp	x20, x19, [sp, #32]             // 16-byte Folded Spill
	mov	x29, sp
	mov	w19, w9
	mov	w20, w0
	adrp	x21, main.two
	add	x21, x21, :lo12:main.two
	str	wzr, [x29, #28]
.LBB3_1:                                // =>This Inner Loop Header: Depth=1
	ldr	w8, [x29, #28]
	cmp	w8, #1
	b.gt	.LBB3_4
// %bb.2:                               //   in Loop: Header=BB3_1 Depth=1
	mov	x8, x19
	mov	x9, sp
	//APP
	//NO_APP
	add	x8, x8, #15
	and	x8, x8, #0xfffffffffffffff0
	sub	x8, x9, x8
	mov	sp, x8
	ldr	w9, [x29, #28]
	strb	w9, [x8]
	//APP
	//NO_APP
	ldrsw	x8, [x29, #28]
                                        // kill: def $w8 killed $w8 killed $x8
	smaddl	x0, w8, w20, x21
	add	w8, w8, #1
	str	w8, [x29, #28]
	bl	setjmp
	cbz	w0, .LBB3_1
// %bb.3:
	ldr	w0, [x29, #28]
	mov	sp, x29
	ldp	x20, x19, [sp, #32]             // 16-byte Folded Reload
	ldr	x21, [sp, #16]                  // 8-byte Reload
	ldp	x29, x30, [sp], #48             // 16-byte Folded Reload
	ret
.LBB3_4:
	mov	w8, #5                          // =0x5
	adrp	x0, main.two
	add	x0, x0, :lo12:main.two
	mov	w1, #1                          // =0x1
	str	w8, [x29, #28]
	bl	longjmp
.Lfunc_end3:
	.size	twice, .Lfunc_end3-twice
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

	.type	main.two,@object                // @main.two
	.local	main.two
	.comm	main.two,800,8
