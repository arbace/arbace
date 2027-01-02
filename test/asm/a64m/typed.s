# What is typed on the serial line comes by interrupt (doc/asm/KERNEL-EMU-SURVEY.md §8): the kernel sleeps in wfi, the handler takes four bytes at most each time,
# so that the receive interrupt (from 8 bytes on) and the timeout's (for the last ones) hold the line until all is read; then the line is quiet.
# Then something is typed while the kernel counts and asks the line for nothing: the interrupt comes all the same.
# with: lib/virt.s
# section-start: .text=0x40200000
# run: --type What\x20is\x20typed\x20comes\x20by\x20interrupt.\r --after ready: --late And\x20late.\r
# stdout: "ready:\n"
# stdout: "What is typed comes by interrupt.\n"
# stdout: "interrupts 0000000000000009 0000000000000050 0000000000000040\n"
# stdout: "quiet 0000000000000000 0000000000000000 0000000000000010\n"
# stdout: "counting\n"
# stdout: "And late.\n"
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
	// x19 how many interrupts, x20 where the next byte goes, x21 the first's UARTMIS, x22 the last's; x25 the distributor, x26 the processor's interface, x27 the line
_start:	bl	v_init
	mov	x25, #0x08000000
	add	x26, x25, #0x10000
	mov	x27, #0x09000000
	mov	x19, #0
	adr	x20, text
	adr	x0, taken
	adr	x1, hook
	str	x0, [x1]
	mov	w0, #1
	str	w0, [x25]
	str	w0, [x26]
	strb	w0, [x25, #0x821]		// 33 to this processor
	mov	w0, #0xf0
	str	w0, [x26, #4]
	mov	w0, #0xa0
	strb	w0, [x25, #0x421]
	mov	w0, #2
	str	w0, [x25, #0x104]
	mov	w0, #0x70			// the buffers on
	str	w0, [x27, #0x2c]
	mov	w0, #0x12			// at the half
	str	w0, [x27, #0x34]
	mov	w0, #0x50			// receive, and its timeout
	str	w0, [x27, #0x38]
	mov	w0, #0x301
	str	w0, [x27, #0x30]
	line	"ready:"
	bl	nl
1:	adr	x0, text			// to sleep until the carriage return is there
	cmp	x20, x0
	b.eq	2f
	ldurb	w1, [x20, #-1]
	cmp	w1, #13
	b.eq	3f
2:	wfi
	msr	daifclr, #2
	nop
	msr	daifset, #2
	b	1b
3:	sturb	wzr, [x20, #-1]
	adr	x0, text
	bl	say
	bl	nl
	line	"interrupts"
	mov	x0, x19
	bl	hex
	mov	x0, x21
	bl	hex
	mov	x0, x22
	bl	hex
	bl	nl
	line	"quiet"
	ldr	w0, [x27, #0x40]
	bl	hex
	ldr	w0, [x25, #0x204]
	bl	hex
	ldr	w0, [x27, #0x18]
	mov	w1, #0x50
	and	w0, w0, w1
	bl	hex
	bl	nl
	line	"counting"
	bl	nl
	adr	x20, text
	str	xzr, [x20]
	msr	daifclr, #2
4:	add	x23, x23, #1			// until the carriage return is there
	adr	x0, text
	cmp	x20, x0
	b.eq	4b
	ldurb	w1, [x20, #-1]
	cmp	w1, #13
	b.ne	4b
	msr	daifset, #2
	mov	w1, #10
	sturb	w1, [x20, #-1]
	strb	wzr, [x20]
	bl	say
	b	finish

taken:	ldr	w9, [x26, #12]
	cmp	w9, #33
	b.ne	9f
	ldr	w22, [x27, #0x40]
	cbnz	x19, 1f
	mov	x21, x22
1:	add	x19, x19, #1
	mov	w2, #4
2:	ldr	w1, [x27, #0x18]
	tbnz	w1, #4, 8f
	ldr	w1, [x27]
	strb	w1, [x20], #1
	subs	w2, w2, #1
	b.ne	2b
8:	str	w9, [x26, #16]
9:	ret

	.balign	8
text:	.space	64
