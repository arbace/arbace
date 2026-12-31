# What a kernel owes a processor with an instruction cache, a TLB and a pipeline, and one memory lets pass (doc/asm/KERNEL-EMU-SURVEY.md §8, "What the machine lets
# pass"): each thing once as it should be and once or twice left out. The console is the same either way; what is told at the run's end is `# owed:`.
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
# stdout: "code 0000000000000001 0000000000000002 0000000000000003 0000000000000004\n"
# stdout: "pages 0000000000000011 0000000000000022 0000000000000033 0000000000000044 0000000000000055\n"
# stdout: "unit 0000000000000007\n"
# stdout: "taken 0000000000000003\n"
# stdout: "end\n"
# owed: a page led elsewhere without tlbi: 2
# owed: an interrupt given back that wasn't the last taken: 1
# owed: code changed without ic: 2
# owed: memory reached before the isb after a register of the translation: 1
# owed: a device's register that isn't modelled: 2
# owed: the floating-point unit used before the isb after CPACR_EL1: 1
	.globl	_start
	.text
	.macro	name text
	adr	x0, 7f
	bl	say
	b	8f
7:	.asciz	"\text"
	.balign	4
8:
	.endm
	.macro	place n, label			// ptes[n] leads to label, for nobody told
	adr	x1, \label
	ldr	x2, =0x0060000000000707
	orr	x1, x1, x2
	adr	x9, ptes
	str	x1, [x9, #8 * \n]
	dsb	ish
	.endm
	.macro	first				// a word of the first page
	ldr	x0, [x19]
	bl	hex
	.endm
_start:	bl	v_init
	bl	mmu_on
	mov	x19, #0xffff000000000000
	name	"code"
	adr	x20, spot			// changed as it should be, by its line, then not at all, then by another line, then by all
	bl	spot
	bl	hex
	ldr	w1, =0xd2800040			// mov x0, #2
	str	w1, [x20]
	dc	cvau, x20
	dsb	ish
	ic	ivau, x20
	dsb	ish
	isb
	bl	spot
	bl	hex
	ldr	w1, =0xd2800060			// mov x0, #3
	str	w1, [x20]
	dsb	ish
	add	x2, x20, #64
	ic	ivau, x2
	dsb	ish
	isb
	bl	spot
	bl	hex
	ldr	w1, =0xd2800080			// mov x0, #4
	str	w1, [x20]
	dsb	ish
	isb
	bl	spot
	bl	hex
	ic	ialluis
	bl	nl
	name	"pages"
	place	0, page1
	first
	place	0, page2				// by its address, of any ASID
	lsr	x1, x19, #12
	and	x1, x1, #0xfffffffffff
	tlbi	vaae1is, x1
	dsb	ish
	isb
	first
	place	0, page3				// by the page's behind it
	lsr	x1, x19, #12
	and	x1, x1, #0xfffffffffff
	add	x1, x1, #1
	tlbi	vaae1is, x1
	dsb	ish
	isb
	first
	place	0, page4				// through nothing, and an ASID's that a kernel's page hasn't
	adr	x9, ptes
	str	xzr, [x9]
	dsb	ish
	place	0, page4
	tlbi	aside1is, xzr
	dsb	ish
	isb
	first
	place	0, page5				// by all
	tlbi	vmalle1is
	dsb	ish
	isb
	first
	mrs	x3, ttbr0_el1			// another ASID in use: memory is reached before the isb, once
	orr	x4, x3, #0x1000000000000
	msr	ttbr0_el1, x4
	isb
	ldr	x4, [x19]
	msr	ttbr0_el1, x3
	ldr	x4, [x19]
	isb
	ldr	x4, [x19]
	bl	nl
	name	"unit"
	mov	x1, #0x300000
	msr	cpacr_el1, x1
	isb
	fmov	d0, #7.0
	msr	cpacr_el1, xzr
	isb
	msr	cpacr_el1, x1
	fcvtzs	x0, d0
	isb
	fcvtzs	x0, d0
	bl	hex
	bl	nl
	name	"taken"
	ldr	x9, =0x08000000			// the distributor, then the processor's side
	mov	w1, #1
	str	w1, [x9]
	add	x10, x9, #0x10000
	mov	w2, #0xff
	str	w2, [x10, #4]
	str	w1, [x10]
	ldr	w3, =0x02000003			// number 3 to oneself, twice
	str	w3, [x9, #0xf00]
	ldr	w4, [x10, #0xc]
	str	w4, [x10, #0x10]
	str	w3, [x9, #0xf00]
	ldr	w4, [x10, #0xc]
	mov	x0, x4
	str	w1, [x10, #0xd0]		// GICC_APR0, and the serial line's errors
	mov	x5, #0x09000000
	ldr	w5, [x5, #4]
	add	w4, w4, #1
	str	w4, [x10, #0x10]
	bl	hex
	bl	nl
	b	finish

	.ltorg
	.balign	64
spot:	mov	x0, #1
	ret
	.balign	4096
page1:	.quad	0x11
	.balign	4096
page2:	.quad	0x22
	.balign	4096
page3:	.quad	0x33
	.balign	4096
page4:	.quad	0x44
	.balign	4096
page5:	.quad	0x55
	.balign	4096
