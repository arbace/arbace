# Two builds of one program, of our own writing, that write their own code through a page which leads there for a moment (doc/asm/KERNEL-EMU-SURVEY.md §8,
# go/arbace/twin/patch.ae). A line that begins with #LETTERS| is in the builds these letters name, #!LETTERS| in all but those (bin/repr-asm a64m-check).
#   a, b  the same, with the code at another place in b
#   c     two instructions of one function, each at the other's place
#   d     two instructions written at one place, in the other order: another one stands there at the end
#   e     a jump on another condition to the same function
#   f     the same jump into the midst of a function, but another function stands there
#   g     the same `adr`, but another variable stands there
#   h     another instruction, by a function that isn't judged, through a page that still leads there at the end
#   i     another instruction, by the code's own address
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext
	.text
	.set	WIN, 0xffff000000000000
	.macro	page label, n			// ptes[n] leads to the page of label
	adr	x9, \label
	and	x9, x9, #0xfffffffffffff000
	ldr	x10, =0x0060000000000707
	orr	x9, x9, x10
	str	x9, [x21, #8 * \n]
	dsb	ish
	tlbi	vmalle1is
	dsb	ish
	isb
	.endm
	.macro	poke label, n, word=		// the instruction in w10, or word, put at label through ptes[n]
	.ifnb \word
	ldr	w10, =\word
	.endif
	adr	x11, \label
	and	x11, x11, #0xfff
	add	x11, x11, x19
	str	w10, [x11, #4096 * \n]
	dsb	ish
	.endm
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
work:	mov	x19, #WIN
	adr	x21, ptes
	page	spot, 0
#!c|	poke	.Lplace1, 0, 0xd2800021		// mov x1, #1
#!c|	poke	.Lplace2, 0, 0xd2800042		// mov x2, #2
#c|	poke	.Lplace1, 0, 0xd2800042
#c|	poke	.Lplace2, 0, 0xd2800021
#!d|	poke	.Lplace3, 0, 0xd2800063		// mov x3, #3
#!d|	poke	.Lplace3, 0, 0xd2800083		// mov x3, #4
#d|	poke	.Lplace3, 0, 0xd2800083
#d|	poke	.Lplace3, 0, 0xd2800063
	adr	x12, far
	adr	x13, .Lplace4
	sub	x12, x12, x13
	lsl	x12, x12, #3
	ldr	w10, =0x54000000		// b.eq
#e|	ldr	w10, =0x54000001		// b.ne
	orr	w10, w10, w12
	poke	.Lplace4, 0
	poke	.Lplace5, 0, 0x14000000+(.Lmid-.Lplace5)/4	// b one+4
	poke	.Lplace6, 0, 0x10000006+((.Ldata-.Lplace6)/4<<5)	// adr x6, left
	page	spare, 0			// and it leads elsewhere
	page	open, 1
#!h|	poke	open, 1, 0xd28000a5		// mov x5, #5
#h|	poke	open, 1, 0xd28000c5		// mov x5, #6
	adr	x11, plain
#!i|	ldr	w10, =0xd28000c7		// mov x7, #6
#i|	ldr	w10, =0xd28000e7		// mov x7, #7
	str	w10, [x11]
	dsb	ish
	ret
	.size	work, .-work

	.type	rest, @function
rest:	ret					// the judge's, so that a copy of the memory is kept
	.size	rest, .-rest
	.ltorg

	.balign	4096
#b|	.space	64
	.type	spot, @function
spot:	mov	x0, #1
.Lplace1:	nop
.Lplace2:	nop
.Lplace3:	nop
.Lplace4:	nop
.Lplace5:	nop
.Lplace6:	nop
	ret
	.size	spot, .-spot
	.type	far, @function
far:	ret
	.size	far, .-far
	.macro	fun name
	.type	\name, @function
\name:	nop
	nop
	ret
	.size	\name, .-\name
	.endm
	.macro	var name
	.type	\name, @object
\name:	.quad	0
	.size	\name, 8
	.endm
	.set	.Lmid, .+4
#!f|	fun	one
	fun	two
#f|	fun	one
	.balign	8
	.set	.Ldata, .
#!g|	var	left
	var	right
#g|	var	left
	.balign	4096
	.type	open, @function
open:	nop
	ret
	.size	open, .-open
	.type	plain, @function
plain:	nop
	ret
	.size	plain, .-plain
	.balign	4096
_etext:

	.data
	.balign	4096
	.type	spare, @object
spare:	.space	4096
	.size	spare, 4096
