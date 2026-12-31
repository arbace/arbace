# Two builds of one program, of our own writing, that write instructions into their own code through a page which leads there for a moment, two of them side by side with
# nothing between (doc/asm/KERNEL-EMU-SURVEY.md §8, go/arbace/twin/patch.ae). A line that begins with #LETTERS| is in the builds these letters name, #!LETTERS| in all but
# those (bin/repr-asm a64m-check).
#   a, b  the same: two calls; b has its functions further apart
#   c     the same: an address of a variable, which is further away in c
#   d     the two calls each other's
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext
	.text
	.set	WIN, 0xffff000000000000
_stext:
	.type	_start, @function
_start:	bl	v_init
	bl	mmu_on
	bl	work
	bl	rest
	mov	x0, #0x0008			// SYSTEM_OFF
	movk	x0, #0x8400, lsl #16
	hvc	#0
	b	.
	.size	_start, .-_start

	.type	work, @function
work:	mov	x19, x30
	mov	x0, #0
	adr	x1, spot
	ldr	x2, =0x0060000000000707
	orr	x1, x1, x2
	bl	put
	mov	x3, #WIN
#!d|	ldr	w4, =0x94000000+(one-.Lcalls)/4
#!d|	ldr	w5, =0x94000000+(two-.Lcalls-4)/4
#d|	ldr	w4, =0x94000000+(two-.Lcalls)/4
#d|	ldr	w5, =0x94000000+(one-.Lcalls-4)/4
	str	w4, [x3, #4]
	str	w5, [x3, #8]
	dsb	ish
	ldr	w6, =0x10000006+((left-.Lplace)/4<<5)	// adr x6, left
	str	w6, [x3, #16]
	dsb	ish
	mov	x0, #0
	mov	x1, #0
	bl	put
	ret	x19
	.size	work, .-work

	.type	rest, @function
rest:	ret					// the judge's, so that a copy of the memory is kept
	.size	rest, .-rest
	.ltorg

	.balign	4096
	.type	spot, @function
spot:	mov	x0, #1
.Lcalls:	nop
	nop
	mov	x0, #2
.Lplace:	nop
	ret
	.size	spot, .-spot
#b|	.space	64
	.type	one, @function
one:	ret
	.size	one, .-one
#b|	.space	64
	.type	two, @function
two:	ret
	.size	two, .-two
	.balign	256
#c|	.space	64
	.type	left, @object
left:	.quad	0
	.size	left, 8
_etext:
