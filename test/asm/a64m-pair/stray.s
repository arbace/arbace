# Two builds of one program, of our own writing, in which SP holds for a moment an address that is no stack's (doc/asm/KERNEL-EMU-SURVEY.md §8): `higher` tells the higher of two
# addresses, and keeps one of them in SP meanwhile. A line that begins with #LETTERS| is in the builds these letters name, #!LETTERS| in all but those (bin/repr-asm
# a64m-check).
#   a, b  the same, by longer code in b
#   c     another number left in a variable whose address SP held
#   d     another number left in memory that is no variable, whose address SP held
#   e     the variable's store is behind the `dsb` that stands before it in a
# with: lib/virt.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext
	.set	AWAY, 0x44004000		// memory behind the image
	.text
_stext:
	.type	_start, @function
_start:	bl	v_init
	ldr	x0, =word+16
	ldr	x1, =word+32
	bl	higher
	ldr	x0, =AWAY+256
	ldr	x1, =AWAY+128
	bl	higher
	bl	work
	mov	x0, #0x0008			// SYSTEM_OFF
	movk	x0, #0x8400, lsl #16
	hvc	#0
	b	.
	.size	_start, .-_start

	.type	higher, @function
higher:	mov	x2, sp				// x0 = the higher of x0 and x1
	mov	sp, x1
	cmp	sp, x0
	csel	x0, x0, x1, lo
	mov	sp, x2
	ret
	.size	higher, .-higher

	.type	work, @function
work:	ldr	x9, =word
	ldr	x10, =AWAY+64
	mov	x11, #5
	mov	x12, #6
#c|	mov	x11, #7
#d|	mov	x12, #7
#b|	nop
	str	x12, [x10]
#!e|	str	x11, [x9]
	dsb	ish
#e|	str	x11, [x9]
	dsb	ish
	ret
	.size	work, .-work
	.ltorg
_etext:

	.data
	.balign	4096
	.type	word, @object
word:	.space	64
	.size	word, 64
