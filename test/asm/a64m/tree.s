# The device tree as a guest finds it (the devicetree specification, 5: x0 at the entry): where the memory is and how much, the seed of the random source,
# as numbers of eight bytes or `none`, and then the memory itself: its last eight bytes as they are found, which nobody has written, then the first and the last
# written, both, and read again. Translation is off, and so are the caches.
# with: lib/virt.s
# section-start: .text=0x40200000
# run: --mem 16 --seed thirty-two-letters-and-no-secret
# stdout: "memory 0000000040000000 0000000001000000\n"
# stdout: "seed 7468697274792d74 776f2d6c65747465 72732d616e642d6e 6f2d736563726574\n"
# stdout: "found 0000000000000000\n"
# stdout: "first 0000000040000000 ffffffffbfffffff\n"
# stdout: "last 0000000040fffff8 ffffffffbf000007\n"
# stdout: "end\n"
	.globl	_start
	.text
	// x19 the token, x20 the strings, x21 the node's name, x22 the property's length, x23 its value, x24 the seed's length, x25 its value, x26 the memory, x27 its size
_start:	bl	v_init
	mov	x24, #0
	ldr	w1, [x0, #8]
	rev	w1, w1
	add	x19, x0, x1
	ldr	w1, [x0, #12]
	rev	w1, w1
	add	x20, x0, x1
1:	ldr	w1, [x19], #4
	rev	w1, w1
	cmp	w1, #9				// the end
	b.eq	8f
	cmp	w1, #3
	b.eq	3f
	cmp	w1, #1
	b.ne	1b
	mov	x21, x19
2:	ldrb	w1, [x19], #1
	cbnz	w1, 2b
	b	4f
3:	ldr	w22, [x19], #4			// a property: its length, its name's place
	rev	w22, w22
	ldr	w1, [x19], #4
	rev	w1, w1
	add	x2, x20, x1
	mov	x23, x19
	add	x19, x19, x22
	adr	x3, reg
	bl	begins
	b.ne	5f
	mov	x2, x21
	adr	x3, memory
	bl	begins
	b.ne	4f
	ldp	w1, w2, [x23]
	bl	eight
	mov	x26, x0
	ldp	w1, w2, [x23, #8]
	bl	eight
	mov	x27, x0
	b	4f
5:	adr	x3, rngseed
	bl	begins
	b.ne	4f
	mov	x2, x21
	adr	x3, chosen
	bl	begins
	csel	x24, x22, x24, eq
	csel	x25, x23, x25, eq
4:	add	x19, x19, #3
	and	x19, x19, #0xfffffffffffffffc
	b	1b

8:	adr	x0, memory
	bl	say
	mov	x0, x26
	bl	hex
	mov	x0, x27
	bl	hex
	bl	nl
	adr	x0, seed
	bl	say
	cbnz	x24, 9f
	adr	x0, none
	bl	say
9:	cmp	x24, #8
	b.lo	10f
	ldp	w1, w2, [x25], #8
	bl	eight
	bl	hex
	sub	x24, x24, #8
	b	9b
10:	bl	nl
	add	x27, x26, x27
	sub	x27, x27, #8
	adr	x0, found
	bl	say
	ldr	x0, [x27]
	bl	hex
	bl	nl
	mvn	x0, x26				// each has its own address, turned over
	str	x0, [x26]
	mvn	x0, x27
	str	x0, [x27]
	dsb	sy
	adr	x0, first
	bl	say
	mov	x0, x26
	bl	hex
	ldr	x0, [x26]
	bl	hex
	bl	nl
	adr	x0, last
	bl	say
	mov	x0, x27
	bl	hex
	ldr	x0, [x27]
	bl	hex
	bl	nl
	b	finish

	// eight: x0 is the number of two words of the tree, w1 and w2
eight:	rev	w1, w1
	rev	w2, w2
	orr	x0, x2, x1, lsl #32
	ret
	// begins: whether the string at x2 begins with the one at x3; x2 stays
begins:	mov	x6, x2
1:	ldrb	w4, [x3], #1
	cbz	w4, 2f
	ldrb	w5, [x6], #1
	cmp	w4, w5
	b.eq	1b
	ret
2:	cmp	x0, x0
	ret
memory:	.asciz	"memory"
reg:	.asciz	"reg"
rngseed: .asciz	"rng-seed"
chosen:	.asciz	"chosen"
seed:	.asciz	"seed"
none:	.asciz	" none"
found:	.asciz	"found"
first:	.asciz	"first"
last:	.asciz	"last"
