# arm64's judge of single functions on the flat dialect (doc/core/SPEC.md §47.5): every function of `functions` is called with every register
# seeded, and the 31 general registers, SP and the 32 vector registers as it leaves them and the memory at `area` are written to stdout, 1024
# bytes a function. The stack and the area are the program's own, so that every address is the same wherever it runs. The processor's output
# is mach-arm64-state.txt.
# exit: 0
# judge: cpu
# with: mach-arm64-musl.s
	.text
	.globl	_start
_start:
	adrp	x0, stack_top
	add	x0, x0, :lo12:stack_top
	mov	sp, x0
	adrp	x19, functions
	add	x19, x19, :lo12:functions
	adrp	x0, next
	str	x19, [x0, :lo12:next]
1:	adrp	x0, next
	ldr	x19, [x0, :lo12:next]
	ldr	x1, [x19], #8
	cbz	x1, 9f
	str	x19, [x0, :lo12:next]
	adrp	x0, target
	str	x1, [x0, :lo12:target]
	// the area: 32 words of a small sequence
	adrp	x0, area
	add	x0, x0, :lo12:area
	mov	x2, #32
	movz	x3, #0x7c15
	movk	x3, #0x7f4a, lsl #16
	movk	x3, #0x79b9, lsl #32
	movk	x3, #0x9e37, lsl #48
	mov	x4, x3
	mov	x5, #0x55
2:	str	x4, [x0], #8
	add	x4, x4, x3
	eor	x4, x4, x5
	subs	x2, x2, #1
	b.ne	2b
	// the vector registers: 16 bytes of the area from 4 times their number on
	sub	x0, x0, #256
	.irp	r, 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28, 29, 30, 31
	ldur	q\r, [x0, #(4 * \r)]
	.endr
	// the general registers: x0 the area, x1 5, the others seeds
	mov	x1, #5
	mov	x2, #-3
	movz	x3, #0xdef0
	movk	x3, #0x9abc, lsl #16
	movk	x3, #0x5678, lsl #32
	movk	x3, #0x1234, lsl #48
	mov	x4, #0x80000000
	mov	x5, #77
	mov	x6, #-1
	mov	x7, #0x7fffffffffffffff
	.irp	r, 8, 9, 10, 11, 12, 13, 14, 15, 16, 17, 18, 19, 20, 21, 22, 23, 24, 25, 26, 27, 28
	mov	x\r, #(0x1000 + \r)
	.endr
	mov	x29, #0x2000
	adrp	x30, target
	ldr	x30, [x30, :lo12:target]
	sub	sp, sp, #1024
	blr	x30
	stp	x0, x1, [sp]
	stp	x2, x3, [sp, #16]
	stp	x4, x5, [sp, #32]
	stp	x6, x7, [sp, #48]
	stp	x8, x9, [sp, #64]
	stp	x10, x11, [sp, #80]
	stp	x12, x13, [sp, #96]
	stp	x14, x15, [sp, #112]
	stp	x16, x17, [sp, #128]
	stp	x18, x19, [sp, #144]
	stp	x20, x21, [sp, #160]
	stp	x22, x23, [sp, #176]
	stp	x24, x25, [sp, #192]
	stp	x26, x27, [sp, #208]
	stp	x28, x29, [sp, #224]
	str	x30, [sp, #240]
	mov	x1, sp
	str	x1, [sp, #248]
	stp	q0, q1, [sp, #256]
	stp	q2, q3, [sp, #288]
	stp	q4, q5, [sp, #320]
	stp	q6, q7, [sp, #352]
	stp	q8, q9, [sp, #384]
	stp	q10, q11, [sp, #416]
	stp	q12, q13, [sp, #448]
	stp	q14, q15, [sp, #480]
	stp	q16, q17, [sp, #512]
	stp	q18, q19, [sp, #544]
	stp	q20, q21, [sp, #576]
	stp	q22, q23, [sp, #608]
	stp	q24, q25, [sp, #640]
	stp	q26, q27, [sp, #672]
	stp	q28, q29, [sp, #704]
	stp	q30, q31, [sp, #736]
	mov	x0, #1
	mov	x1, sp
	mov	x2, #768
	mov	x8, #64
	svc	#0
	mov	x0, #1
	adrp	x1, area
	add	x1, x1, :lo12:area
	mov	x2, #256
	mov	x8, #64
	svc	#0
	add	sp, sp, #1024
	b	1b
9:	mov	x0, #0
	mov	x8, #94
	svc	#0

# conditional selects after comparisons, signed and unsigned: csel, csinc, csneg, csinv and their aliases cset, csetm, cinc, cinv; ccmp, and
# ccmn whose N and Z are read; gt and le after a comparison of equal numbers
selects:
	cmp	x1, x2
	csel	x9, x3, x4, gt
	csel	x10, x3, x4, hi
	csinc	x11, x5, x6, lt
	csneg	x12, x5, x7, ge
	cset	w13, lo
	csetm	x14, mi
	cmn	x6, #1
	cinc	x15, x15, eq
	csneg	w16, w5, w2, cc
	ccmp	x1, #5, #4, ne
	cset	x17, eq
	cmp	w4, #0
	csel	w19, w1, w2, lt
	cinv	x20, x3, vs
	adds	x21, x7, #1
	csinv	x22, x5, x3, vc
	ccmn	w2, #3, #2, ge
	cset	w23, hs
	cset	w24, eq
	cset	w25, mi
	cmp	x1, #5
	csel	x26, x3, x4, gt
	csel	x27, x3, x4, le
	ret

# bitfields and the shifts they alias: ubfx, sbfx, bfi, bfxil, ubfiz, sbfiz, lsl, lsr, asr, the extensions, extr and ror
fields:
	ubfx	x9, x3, #12, #20
	sbfx	x10, x3, #28, #8
	sbfx	w11, w4, #31, #1
	bfi	x12, x3, #40, #16
	ubfiz	x13, x5, #7, #9
	sbfiz	w14, w2, #3, #10
	bfxil	x15, x6, #5, #11
	lsl	x16, x3, #9
	lsr	w17, w3, #7
	asr	x19, x2, #1
	asr	w20, w4, #31
	sxtb	x21, w3
	sxth	w22, w3
	uxtb	w23, w3
	sxtw	x24, w4
	extr	x25, x3, x7, #17
	ror	w26, w3, #5
	ubfx	w27, w3, #4, #24
	extr	x28, x3, x7, #0
	ror	w3, w3, #5
	ret

# a chain of single-bit tests (tbz above bit 31 where the bit 32 below differs), the bits of x3's low half counted by tbz in a loop, and a
# jump through a register back into the middle of a block
chains:
	mov	x9, #0
	tbz	x3, #0, 1f
	orr	x9, x9, #1
1:	tbnz	x3, #4, 2f
	orr	x9, x9, #2
2:	tbz	w4, #31, 3f
	orr	x9, x9, #4
3:	tbnz	x7, #63, 4f
	orr	x9, x9, #8
4:	tbz	x6, #40, 5f
	orr	x9, x9, #16
5:	tbz	x3, #35, 9f
	orr	x9, x9, #32
9:	mov	w10, w3
	mov	x11, #0
6:	tbz	x10, #0, 7f
	add	x11, x11, #1
7:	lsr	x10, x10, #1
	cbnz	x10, 6b
	tbnz	x11, #0, 8f
	add	x11, x11, #100
	// a jump back into a block, to a place no name says: x25 is 3 the first time through, 10 the second
8:	cmp	x1, #0
	cset	x26, lo
	mov	x25, #3
	mov	x24, #0
.Lchains.back:
	add	x24, x24, x25
	cbnz	x26, 11f
	mov	x26, #1
	mov	x25, #10
	adrp	x12, .Lchains.back
	add	x12, x12, :lo12:.Lchains.back
	br	x12
11:	ret

# frames: a prologue and an epilogue with writeback, a recursion seven deep, and pairs walked before and after the access
frames:
	stp	x29, x30, [sp, #-48]!
	mov	x29, sp
	stp	x19, x20, [sp, #16]
	str	x21, [sp, #32]
	mov	x19, x0
	mov	x0, #7
	bl	depth
	str	x0, [x19, #8]
	mov	x1, x19
	ldp	x2, x3, [x1], #16
	ldp	x4, x5, [x1, #16]!
	stp	x5, x2, [x1, #-16]!
	ldr	x6, [x1], #-8
	str	x6, [x1, #8]!
	ldr	x7, [x1, #64]!
	str	x3, [x1], #24
	sub	x20, x1, x19
	str	x20, [x19, #200]
	mov	x21, x29
	ldp	x19, x20, [sp, #16]
	ldr	x21, [sp, #32]
	ldp	x29, x30, [sp], #48
	ret
depth:	cbz	x0, 1f
	stp	x29, x30, [sp, #-32]!
	mov	x29, sp
	str	x0, [sp, #16]
	sub	x0, x0, #1
	bl	depth
	ldr	x1, [sp, #16]
	add	x0, x0, x1
	ldp	x29, x30, [sp], #32
1:	ret

# an exclusive pair's loop that retries (the first reservation is cleared), an acquire-release pair, and LSE's ldadd, swp and cas
atomics:
	add	x9, x0, #160
	mov	w10, #0
1:	ldxr	x11, [x9]
	add	w10, w10, #1
	add	x12, x11, x1
	cmp	w10, #1
	b.ne	2f
	clrex
2:	stxr	w13, x12, [x9]
	cbnz	w13, 1b
	ldaxr	w21, [x9]
	add	w21, w21, #3
	stlxr	w22, w21, [x9]
	add	x14, x0, #168
	ldadd	x5, x15, [x14]
	swpal	w2, w16, [x14]
	add	x17, x0, #176
	ldr	x19, [x17]
	cas	x19, x6, [x17]
	mov	x20, #0
	casal	x20, x7, [x17]
	ret

# the 16-byte atomics (doc/core/SPEC.md §47.8): ldxp and stxp of X pairs and their acquire and release forms, a store-exclusive with no
# reservation, and casp of X and W pairs, each stored when its pair is equal and kept when only its lower half is
wide:
	add	x9, x0, #32
	ldxp	x10, x11, [x9]
	add	x10, x10, x1
	eor	x11, x11, x2
	stxp	w12, x10, x11, [x9]
	ldaxp	x13, x14, [x9]
	stlxp	w15, x14, x13, [x9]
	stxp	w16, x1, x2, [x9]
	add	x17, x0, #64
	ldp	x20, x21, [x17]
	mov	x22, x3
	mov	x23, x4
	casp	x20, x21, x22, x23, [x17]
	add	x19, x0, #80
	ldr	x24, [x19]
	mov	x25, #7
	caspal	x24, x25, x22, x23, [x19]
	add	x26, x0, #96
	ldr	x2, [x26]
	lsr	x3, x2, #32
	mov	w4, #9
	mov	w5, #11
	caspa	w2, w3, w4, w5, [x26]
	add	x6, x0, #104
	ldr	w8, [x6]
	mov	w9, #1
	caspl	w8, w9, w4, w5, [x6]
	ret

# a switch: a table of the cases' addresses reached by adrp and add, each number of 0 to 9 classed
switch:
	stp	x29, x30, [sp, #-32]!
	mov	x29, sp
	stp	x19, x20, [sp, #16]
	mov	x19, x0
	mov	x20, #0
1:	mov	w1, w20
	bl	kind
	str	x0, [x19, x20, lsl #3]
	add	x20, x20, #1
	cmp	x20, #10
	b.lo	1b
	ldp	x19, x20, [sp, #16]
	ldp	x29, x30, [sp], #32
	ret
kind:	cmp	w1, #5
	b.hi	9f
	adrp	x9, cases
	add	x9, x9, :lo12:cases
	ldr	x10, [x9, w1, uxtw #3]
	br	x10
case0:	mov	x0, #100
	ret
case1:	add	x0, x1, #7
	ret
case2:	lsl	x0, x1, #5
	ret
case3:	neg	x0, x1
	ret
case4:	mvn	x0, x1
	ret
case5:	mov	x0, #-5
	ret
9:	mov	x0, #0x99
	ret

# musl's strlen, from an address that is no multiple of 8 and from one that is
strlens:
	stp	x29, x30, [sp, #-32]!
	mov	x29, sp
	str	x19, [sp, #16]
	mov	x19, x0
	strb	wzr, [x19, #61]
	add	x0, x19, #3
	bl	strlen
	str	x0, [x19, #128]
	add	x0, x19, #56
	bl	strlen
	str	x0, [x19, #136]
	ldr	x19, [sp, #16]
	ldp	x29, x30, [sp], #32
	ret

# musl's memcpy, each of its ways: above 128 bytes, above 64, 32 to 64, 16 to 32, 8 to 16, 4 to 8, 1 to 3, none
copies:
	stp	x29, x30, [sp, #-32]!
	mov	x29, sp
	stp	x19, x20, [sp, #16]
	mov	x19, x0
	adrp	x20, buffer
	add	x20, x20, :lo12:buffer
	add	x0, x20, #3
	add	x1, x19, #1
	mov	x2, #200
	bl	memcpy
	add	x0, x20, #203
	add	x1, x19, #130
	mov	x2, #70
	bl	memcpy
	add	x0, x19, #40
	add	x1, x20, #7
	mov	x2, #150
	bl	memcpy
	add	x0, x19, #190
	add	x1, x20, #190
	mov	x2, #40
	bl	memcpy
	add	x0, x19, #0
	add	x1, x19, #200
	mov	x2, #20
	bl	memcpy
	add	x0, x19, #230
	add	x1, x19, #7
	mov	x2, #13
	bl	memcpy
	add	x0, x19, #243
	add	x1, x19, #11
	mov	x2, #5
	bl	memcpy
	add	x0, x19, #248
	add	x1, x19, #13
	mov	x2, #3
	bl	memcpy
	add	x0, x19, #251
	mov	x1, x19
	mov	x2, #0
	bl	memcpy
	ldp	x19, x20, [sp, #16]
	ldp	x29, x30, [sp], #32
	ret

# musl's memset, each of its ways: blocks of 64 zeroed by dc zva, a loop of pairs of 128 bits, 16 to 96 bytes, 8 to 16, 4 to 8, 1 to 3, none
fills:
	stp	x29, x30, [sp, #-32]!
	mov	x29, sp
	str	x19, [sp, #16]
	mov	x19, x0
	add	x0, x19, #60
	mov	w1, #0
	mov	x2, #180
	bl	memset
	// the zeroed words summed into x20 before anything is written over them: what dc zva alone zeroed is held here
	add	x9, x19, #56
	mov	x20, #0
	mov	x10, #23
1:	ldr	x11, [x9], #8
	add	x20, x20, x11
	subs	x10, x10, #1
	b.ne	1b
	add	x0, x19, #100
	mov	w1, #0x1c3
	mov	x2, #100
	bl	memset
	add	x0, x19, #1
	mov	w1, #0x5a
	mov	x2, #6
	bl	memset
	add	x0, x19, #9
	mov	w1, #0xa5
	mov	x2, #13
	bl	memset
	add	x0, x19, #23
	mov	w1, #0x33
	mov	x2, #2
	bl	memset
	add	x0, x19, #26
	mov	w1, #0x77
	mov	x2, #50
	bl	memset
	add	x0, x19, #210
	mov	w1, #0x6e
	mov	x2, #40
	bl	memset
	add	x0, x19, #250
	mov	w1, #0x11
	mov	x2, #0
	bl	memset
	ldr	x19, [sp, #16]
	ldp	x29, x30, [sp], #32
	ret

# musl's atoi over four texts
numbers:
	stp	x29, x30, [sp, #-32]!
	mov	x29, sp
	str	x19, [sp, #16]
	mov	x19, x0
	adrp	x0, text1
	add	x0, x0, :lo12:text1
	bl	atoi
	sxtw	x0, w0
	str	x0, [x19]
	adrp	x0, text2
	add	x0, x0, :lo12:text2
	bl	atoi
	sxtw	x0, w0
	str	x0, [x19, #8]
	adrp	x0, text3
	add	x0, x0, :lo12:text3
	bl	atoi
	sxtw	x0, w0
	str	x0, [x19, #16]
	adrp	x0, text4
	add	x0, x0, :lo12:text4
	bl	atoi
	str	w0, [x19, #24]
	ldr	x19, [sp, #16]
	ldp	x29, x30, [sp], #32
	ret

# musl's qsort: the 32 words as signed numbers, then 25 of them by their low 16 bits, 10 bytes an element
sorts:
	stp	x29, x30, [sp, #-32]!
	mov	x29, sp
	str	x19, [sp, #16]
	mov	x19, x0
	mov	x1, #32
	mov	x2, #8
	adrp	x3, compare
	add	x3, x3, :lo12:compare
	bl	qsort
	mov	x0, x19
	mov	x1, #25
	mov	x2, #10
	adrp	x3, compare16
	add	x3, x3, :lo12:compare16
	bl	qsort
	ldr	x19, [sp, #16]
	ldp	x29, x30, [sp], #32
	ret
compare:
	ldr	x8, [x0]
	ldr	x9, [x1]
	cmp	x8, x9
	cset	w0, gt
	csinv	w0, w0, wzr, ge
	ret
compare16:
	ldrh	w8, [x0]
	ldrh	w9, [x1]
	sub	w0, w8, w9
	ret

	.section	.rodata
text1:	.asciz	" \t-12345678x"
text2:	.asciz	"+2147483647"
text3:	.asciz	"007"
text4:	.asciz	"\n -2147483648"
	.p2align	3
cases:	.xword	case0, case1, case2, case3, case4, case5
	.data
	.p2align	3
functions:
	.xword	selects, fields, chains, frames, atomics, wide, switch, strlens, copies, fills, numbers, sorts, 0
	.bss
	.p2align	6
area:	.skip	256
next:	.skip	8
target:	.skip	8
	.p2align	4
buffer:	.skip	512
	.skip	8192
stack_top:
	.skip	16
