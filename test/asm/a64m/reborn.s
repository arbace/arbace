# What the interrupt controller has for each processor (IHI 0048B), where two meet in it. First: processor 1 takes an interrupt, switches itself off before it has given it back,
# and is switched on again. Its interface has to be as a reset leaves it (4.4: GICC_CTLR and GICC_PMR 0, no priority running), or the one left open holds every later one back.
# Then a shared interrupt, which is up all the time, aimed at the one and at the other: each has to see at once what the other has written.
# with: lib/virt.s
# section-start: .text=0x40200000
# smp: 2
# run: --slots 0xa000000,0x200,48
# stdout: "first 0000000000000001\n"
# stdout: "a reset's 0000000000000000 0000000000000000 00000000000000ff\n"
# stdout: "then 0000000000000002\n"
# stdout: "aimed at the other 00000000000003ff 0000000000000030\n"
# stdout: "and back 0000000000000030 00000000000003ff\n"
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
	// x25 the distributor, x26 the processor's interface, x27 what processor 1 tells; the two go by steps, and processor 0 alone writes
_start:	bl	v_init
	adr	x27, told
	bl	gic
	adr	x9, leaves
	adr	x10, hook
	str	x9, [x10]
	mov	x3, #0
	bl	turnon
	mov	w0, #1
	bl	await
	ldr	w0, =0x00020001			// the software's interrupt 1 for processor 1
	str	w0, [x25, #0xf00]
1:	mov	x0, #0x0004			// AFFINITY_INFO, until it is off
	movk	x0, #0xc400, lsl #16
	mov	x1, #1
	mov	x2, #0
	hvc	#0
	yield					// the other's turn
	cmp	x0, #1
	b.ne	1b
	line	"first"
	ldr	x0, [x27]
	bl	hex
	bl	nl
	adr	x9, takes
	adr	x10, hook
	str	x9, [x10]
	mov	x3, #1
	bl	turnon
	mov	w0, #2
	bl	await
	line	"a reset's"
	ldr	x0, [x27, #8]
	bl	hex
	ldr	x0, [x27, #16]
	bl	hex
	ldr	x0, [x27, #24]
	bl	hex
	bl	nl
	mov	w0, #3
	bl	post
	ldr	w0, =0x00020002			// and 2
	str	w0, [x25, #0xf00]
	mov	w0, #4
	bl	await
	line	"then"
	ldr	x0, [x27]
	bl	hex
	bl	nl
	mov	w0, #2				// 48, the slot's, aimed at processor 1, and up from here on
	strb	w0, [x25, #0x830]
	mov	w0, #0x10000
	str	w0, [x25, #0x104]
	mov	x0, #0x0a000000
	str	w0, [x0, #0x50]
	bl	both
	line	"aimed at the other"
	bl	tell
	mov	w0, #1
	strb	w0, [x25, #0x830]
	bl	both
	line	"and back"
	bl	tell
	b	finish

both:	stp	x30, x19, [sp, #-16]!		// what each would be signalled: GICC_HPPIR, which takes nothing
	ldr	w28, [x26, #0x18]
	adr	x9, step
	ldar	w19, [x9]
	add	w0, w19, #1
	bl	post
	add	w0, w19, #2
	bl	await
	ldp	x30, x19, [sp], #16
	ret
tell:	stp	x30, x19, [sp, #-16]!
	mov	x0, x28
	bl	hex
	ldr	x0, [x27]
	bl	hex
	bl	nl
	ldp	x30, x19, [sp], #16
	ret

	// processor 1, x0 the life
second:	mov	x19, x0
	adr	x9, vectors
	msr	vbar_el1, x9
	adr	x9, stack1
	mov	sp, x9
	isb
	adr	x27, told
	ldr	x26, =0x08010000
	cbz	x19, 1f
	ldr	w0, [x26]			// before anything is written there
	str	x0, [x27, #8]
	ldr	w0, [x26, #4]
	str	x0, [x27, #16]
	ldr	w0, [x26, #0x14]
	str	x0, [x27, #24]
1:	bl	gic
	add	w0, w19, #1
	bl	post
	mov	x20, #0
2:	msr	daifset, #2			// masked from the look to the wfi, which a masked interrupt ends too
	cbnz	x20, 3f
	wfi
	msr	daifclr, #2
	isb
	b	2b
3:	mov	w21, #4
4:	mov	w0, w21
	bl	post
	add	w21, w21, #1
	mov	w0, w21
	bl	await
	ldr	w0, [x26, #0x18]
	str	x0, [x27]
	add	w21, w21, #1
	b	4b
leaves:	ldr	w9, [x26, #0xc]			// taken, and never given back
	str	x9, [x27]
	mov	x0, #0x0002
	movk	x0, #0x8400, lsl #16		// CPU_OFF
	hvc	#0
	b	.
takes:	ldr	w9, [x26, #0xc]
	str	w9, [x26, #0x10]
	str	x9, [x27]
	mov	x20, #1
	ret

gic:	ldr	x25, =0x08000000		// the distributor on, the software's interrupts enabled, every priority let pass
	add	x26, x25, #0x10000
	mov	w9, #1
	str	w9, [x25]
	ldr	w9, =0xffff
	str	w9, [x25, #0x100]
	mov	w9, #0xf0
	str	w9, [x26, #4]
	mov	w9, #1
	str	w9, [x26]
	ret
turnon:	mov	x0, #0x0003			// CPU_ON, x3 the life
	movk	x0, #0xc400, lsl #16
	mov	x1, #1
	adr	x2, second
	hvc	#0
	ret
post:	adr	x9, step
	stlr	w0, [x9]
	ret
await:	adr	x9, step
1:	ldar	w10, [x9]
	cmp	w10, w0
	b.hs	2f
	yield
	b	1b
2:	ret
	.ltorg
	.balign	16
step:	.word	0
	.balign	16
told:	.quad	0, 0, 0, 0
