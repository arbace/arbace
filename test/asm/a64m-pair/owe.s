# Two builds of one program, of our own writing, that differ in what they owe the processor (doc/asm/KERNEL-EMU-SURVEY.md §8, "What the machine lets pass"). A line that
# begins with #LETTERS| is in the builds these letters name, #!LETTERS| in all but those (bin/repr-asm a64m-check). a owes one thing, a device's register that isn't
# modelled; b as a, by longer code; c uses the floating-point unit, and d the memory, before the `isb` that stands behind it, which nothing else tells of; e gives `ic`
# for the line behind the one it changed; f owes what a does, but in another function.
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:	bl	v_init
	bl	mmu_on
	bl	mend
	bl	unit
	bl	look
	bl	probe
	bl	other
	mov	x0, #0x0008			// SYSTEM_OFF
	movk	x0, #0x8400, lsl #16
	hvc	#0
	b	.
	.size	_start, .-_start

	.type	mend, @function
mend:	mov	x12, x30
	adr	x9, spot
	blr	x9
	ldr	w10, =0xd2800040		// mov x0, #2
	str	w10, [x9]
	dc	cvau, x9
	dsb	ish
	mov	x11, x9
#e|	add	x11, x9, #64
	ic	ivau, x11
	dsb	ish
	isb
	blr	x9
#b|	nop
	ret	x12
	.size	mend, .-mend

	.type	unit, @function
unit:	mov	x9, #0x300000
	msr	cpacr_el1, x9
#c|	fmov	d0, #7.0
	isb
#b|	nop
#!c|	fmov	d0, #7.0
	fcvtzs	x0, d0
	msr	cpacr_el1, xzr
	isb
	ret
	.size	unit, .-unit

	.type	look, @function
look:	mrs	x9, ttbr0_el1
	orr	x10, x9, #0x1000000000000	// another address space
	adr	x11, word
	msr	ttbr0_el1, x10
#d|	ldr	x0, [x11]
	isb
#!d|	ldr	x0, [x11]
	msr	ttbr0_el1, x9
	isb
	ret
	.size	look, .-look

	.type	probe, @function
probe:	mov	x0, #0
	mov	x9, #0x09000000
#b|	nop
#!f|	ldr	w0, [x9, #4]			// the serial line's errors
	ret
	.size	probe, .-probe

	.type	other, @function
other:	mov	x0, #0
	mov	x9, #0x09000000
#f|	ldr	w0, [x9, #4]
	ret
	.size	other, .-other

	.ltorg
	.balign	64
	.type	spot, @function
spot:	mov	x0, #1
	ret
	.size	spot, .-spot
	.balign	128
_etext:

	.data
	.type	word, @object
word:	.quad	5
	.size	word, 8
