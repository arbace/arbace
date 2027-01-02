# The interrupt controller's registers of a byte an interrupt (IHI 0048B: GICD_IPRIORITYR, GICD_ITARGETSR), stored and loaded byte by byte at each of a word's four
# places, beside the word (doc/asm/KERNEL-EMU-SURVEY.md §8); then who gets the interrupts so aimed. Two processors, for with one the targets read as zero; the second stays off.
# with: lib/virt.s
# section-start: .text=0x40200000
# smp: 2
# stdout: "priorities 0000000040302010 0000000000000010 0000000000000020 0000000000000030 0000000000000040\n"
# stdout: "one changed 0000000040902010 0000000050902010 0000000050900010 000000005090006f\n"
# stdout: "targets 0000000001030201 0000000000000001 0000000000000002 0000000000000003 0000000000000001\n"
# stdout: "of two processors 0000000001030301\n"
# stdout: "its own 0000000001010101 0000000000000001\n"
# stdout: "aimed here 0000000000000030 0000000000000032 0000000000000033 00000000000003ff\n"
# stdout: "and now 0000000000000031 00000000000003ff\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	line name
	adr	x0, 7f
	bl	say
	b	9f
7:	.asciz	"\name"
	.balign	4
9:
	.endm
	.macro	putb offset, value
	mov	w0, #\value
	strb	w0, [x25, #\offset]
	.endm
	.macro	getb offset
	ldrb	w0, [x25, #\offset]
	bl	hex
	.endm
	.macro	getw offset
	ldr	w0, [x25, #\offset]
	bl	hex
	.endm
	.macro	take				// the next interrupt, given back at once
	ldr	w0, [x26, #12]
	str	w0, [x26, #16]
	bl	hex
	.endm
	// x25 the distributor, x26 the processor's interface
_start:	bl	v_init
	mov	x25, #0x08000000
	add	x26, x25, #0x10000
	line	"priorities"			// 32 to 35
	putb	0x420, 0x10
	putb	0x421, 0x20
	putb	0x422, 0x30
	putb	0x423, 0x40
	getw	0x420
	getb	0x420
	getb	0x421
	getb	0x422
	getb	0x423
	bl	nl
	line	"one changed"
	putb	0x422, 0x90
	getw	0x420
	putb	0x423, 0x50
	getw	0x420
	putb	0x421, 0x00
	getw	0x420
	putb	0x420, 0x6f
	getw	0x420
	bl	nl
	line	"targets"			// 48 to 51: to the first, the second, both, the first
	putb	0x833, 1
	putb	0x832, 3
	putb	0x831, 2
	putb	0x830, 1
	getw	0x830
	getb	0x830
	getb	0x831
	getb	0x832
	getb	0x833
	bl	nl
	line	"of two processors"		// the others' bits aren't there
	putb	0x831, 0xff
	getw	0x830
	putb	0x831, 2
	bl	nl
	line	"its own"			// 0 to 31 go to the one that asks, whatever is stored
	putb	0x801, 2
	getw	0x800
	getb	0x81b
	bl	nl
	line	"aimed here"			// all four wait
	mov	w0, #1
	str	w0, [x25]
	str	w0, [x26]
	mov	w0, #0xf0
	str	w0, [x26, #4]
	mov	w0, #0xf0000
	str	w0, [x25, #0x104]
	str	w0, [x25, #0x204]
	take
	take
	take
	ldr	w0, [x26, #12]
	bl	hex
	bl	nl
	line	"and now"
	putb	0x831, 1
	take
	ldr	w0, [x26, #12]
	bl	hex
	bl	nl
	b	finish
