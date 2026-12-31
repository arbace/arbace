# Two builds of one program, of our own writing, that write their own code and a variable through a page which leads there for a moment and elsewhere before the next
# `dsb` (doc/asm/KERNEL-EMU-SURVEY.md §8). A line that begins with #LETTERS| is in the builds these letters name, #!LETTERS| in all but those (bin/repr-asm a64m-check).
# b is as a, with the code and the variable at another place in their pages; c makes the variable's store behind the `dsb` that stands before it in a; d stores
# another number, which is counted: the judge would look for it where the page leads at the call's end; e writes another instruction into the code.
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext
	.text
	.macro	lead label			// ptes[0] leads to the page of label, and nothing is held of where it led
	adr	x9, \label
	and	x9, x9, #0xfffffffffffff000
	ldr	x10, =0x0060000000000707
	orr	x9, x9, x10
	str	x9, [x21]
	.endm
	.macro	hold
	dsb	ish
	tlbi	vmalle1is
	dsb	ish
	isb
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
work:	mov	x19, #0xffff000000000000
	adr	x21, ptes
	lead	spot
	hold
	adr	x9, spot
	and	x9, x9, #0xfff
	ldr	w10, =0xd2800040		// mov x0, #2
#e|	add	w10, w10, #0x20			// mov x0, #3
	str	w10, [x19, x9]
	lead	spare
	hold
	lead	word
	hold
	adr	x11, word
	and	x11, x11, #0xfff
	mov	w12, #5
#d|	mov	w12, #6
#!c|	str	w12, [x19, x11]
#!c|	lead	spare
	dsb	ishst
#c|	str	w12, [x19, x11]
#c|	lead	spare
	dsb	ish
	tlbi	vmalle1is
	dsb	ish
	isb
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
	ret
	.size	spot, .-spot
	.balign	4096
_etext:

	.data
	.balign	4096
#b|	.space	128
	.type	word, @object
word:	.quad	0
	.size	word, 8
	.balign	4096
	.type	spare, @object
spare:	.space	4096
	.size	spare, 4096
