# The timers and the interrupt controller (doc/asm/KERNEL-EMU-SURVEY.md §8): a GICv2 at QEMU virt's addresses, the virtual timer (27), the physical one (30),
# software interrupts, the serial line's (33): what is masked, what waits, what comes first, what comes while another is handled; wfi.
# with: lib/virt.s
# section-start: .text=0x40200000
# stdout: "distributor 0000000000000000 0000000000000002\n"
# stdout: "priorities 0000000080000000\n"
# stdout: "masked 0000000000000080 0000000000000005 000000000000001b 0000000000000001\n"
# stdout: "taken 000000000000001b\n"
# stdout: "nothing 00000000000003ff 0000000000000000\n"
# stdout: "later 0000000000000001 0000000000000005 000000000000001b 0000000000000001\n"
# stdout: "a timer without its interrupt 0000000000000007 0000000000000000 0000000000000000\n"
# stdout: "the priority's mask 0000000000000000 00000000000003ff 0000000000000080 000000000000001b\n"
# stdout: "two at once 000000000000001b 000000000000001e\n"
# stdout: "one while the other is handled 000000000000001e 00000000000000a0 000000000000001b 00000000000000a0\n"
# stdout: "by software 0000000000000028 0000000000000005 0000000000000003\n"
# stdout: "switched off 0000000000000000 0000000000000001 0000000000000000\n"
# stdout: "the serial line 0000000000000021 0000000000000020 0000000000000090\n"
# stdout: "end\n"
	.globl	_start
	.text
	.macro	line name			// name, then x0 to x3 as the program left them in x21 to x24
	adr	x0, 7f
	bl	say
	b	9f
7:	.asciz	"\name"
	.balign	4
9:
	.endm
	.macro	val reg
	mov	x0, \reg
	bl	hex
	.endm
	// x25 the distributor, x26 the processor's interface
_start:	bl	v_init
	mov	x25, #0x08000000
	add	x26, x25, #0x10000
	line	"distributor"
	ldr	w21, [x25, #4]
	and	w21, w21, #0xe0			// one processor
	val	x21
	ldr	w21, [x25, #0xfe8]
	ubfx	w21, w21, #4, #4		// architecture 2
	val	x21
	bl	nl
	mov	w0, #1
	str	w0, [x25]
	str	w0, [x26]
	mov	w0, #0xf0
	str	w0, [x26, #4]
	ldr	w0, =0xa0a0a0a0
	str	w0, [x25, #0x400]
	mov	w0, #0x80			// the virtual timer before the physical one
	strb	w0, [x25, #0x41b]
	mov	w0, #0xa0
	strb	w0, [x25, #0x41e]
	strb	w0, [x25, #0x421]
	line	"priorities"
	ldr	w21, [x25, #0x418]
	val	x21
	bl	nl
	ldr	w0, =0x48000000			// 27 and 30
	str	w0, [x25, #0x100]
	mov	w0, #1
	strb	w0, [x25, #0x821]		// 33 to this processor
	mov	w0, #2
	str	w0, [x25, #0x104]
	adr	x0, taken
	adr	x1, hook
	str	x0, [x1]

	line	"masked"			// it waits, seen by the processor's register, the controller's and the timer's
	msr	cntv_tval_el0, xzr
	mov	x0, #1
	msr	cntv_ctl_el0, x0
	isb
	mrs	x21, isr_el1
	val	x21
	mrs	x21, cntv_ctl_el0
	val	x21
	ldr	w21, [x26, #0x18]
	val	x21
	ldr	w21, [x25, #0x200]
	lsr	w21, w21, #27
	val	x21
	bl	nl
	line	"taken"
	msr	daifclr, #2
	nop
	msr	daifset, #2
	bl	nl
	line	"nothing"
	ldr	w21, [x26, #12]
	val	x21
	mrs	x21, isr_el1
	val	x21
	bl	nl

	line	"later"				// wfi: the time goes on to the timer's
	mrs	x22, cntvct_el0
	mov	x0, #6250			// 100 microseconds
	msr	cntv_tval_el0, x0
	mov	x0, #1
	msr	cntv_ctl_el0, x0
	mrs	x21, cntv_ctl_el0
	val	x21
	wfi
	mrs	x21, cntv_ctl_el0
	val	x21
	msr	daifclr, #2
	nop
	msr	daifset, #2
	mrs	x23, cntvct_el0
	sub	x23, x23, x22
	mov	x0, #6250
	cmp	x23, x0
	cset	x21, hs
	val	x21
	bl	nl

	line	"a timer without its interrupt"
	msr	cntv_tval_el0, xzr
	mov	x0, #3
	msr	cntv_ctl_el0, x0
	isb
	mrs	x21, cntv_ctl_el0
	val	x21
	mrs	x21, isr_el1
	val	x21
	msr	cntv_ctl_el0, xzr
	mrs	x21, cntv_ctl_el0
	val	x21
	bl	nl

	line	"the priority's mask"		// 0x80 does not pass a mask of 0x80
	mov	w0, #0x80
	str	w0, [x26, #4]
	msr	cntv_tval_el0, xzr
	mov	x0, #1
	msr	cntv_ctl_el0, x0
	isb
	mrs	x21, isr_el1
	val	x21
	ldr	w21, [x26, #12]
	val	x21
	mov	w0, #0xf0
	str	w0, [x26, #4]
	mrs	x21, isr_el1
	val	x21
	msr	daifclr, #2
	nop
	msr	daifset, #2
	bl	nl

	line	"two at once"			// the one before, then the other
	msr	cntv_tval_el0, xzr
	msr	cntp_tval_el0, xzr
	mov	x0, #1
	msr	cntp_ctl_el0, x0
	msr	cntv_ctl_el0, x0
	isb
	msr	daifclr, #2
	nop
	nop
	msr	daifset, #2
	bl	nl

	line	"one while the other is handled"
	adr	x0, nested
	mov	x1, #1
	str	x1, [x0]
	msr	cntp_tval_el0, xzr
	mov	x0, #1
	msr	cntp_ctl_el0, x0
	isb
	msr	daifclr, #2
	nop
	msr	daifset, #2
	bl	nl

	line	"by software"
	ldr	w0, =0x02000005			// to itself
	str	w0, [x25, #0xf00]
	ldr	w0, =0x00010003			// to the first processor
	str	w0, [x25, #0xf00]
	dsb	sy
	ldr	w21, [x25, #0x200]
	and	w21, w21, #0xffff
	val	x21
	msr	daifclr, #2
	nop
	nop
	msr	daifset, #2
	bl	nl

	line	"switched off"			// 27 not enabled: it waits in the controller alone
	mov	w0, #0x08000000
	str	w0, [x25, #0x180]
	msr	cntv_tval_el0, xzr
	mov	x0, #1
	msr	cntv_ctl_el0, x0
	isb
	mrs	x21, isr_el1
	val	x21
	ldr	w21, [x25, #0x280]
	lsr	w21, w21, #27
	val	x21
	msr	cntv_ctl_el0, xzr
	isb
	ldr	w21, [x25, #0x280]
	lsr	w21, w21, #27
	val	x21
	bl	nl

	mov	x27, #0x09000000		// the serial line's, after a byte is sent
	mov	w0, #0x7ff
	str	w0, [x27, #0x44]
	mov	w0, #0x20
	str	w0, [x27, #0x38]
	line	"the serial line"
	ldr	w21, [x27, #0x40]
	ldr	w22, [x27, #0x18]
	mov	w1, #0x90
	and	w22, w22, w1
	msr	daifclr, #2
	nop
	msr	daifset, #2
	val	x21
	val	x22
	bl	nl
	b	finish

taken:	stp	x19, x30, [sp, #-16]!		// the handler: the interrupt's number, its source quieted, its end told
	ldr	w19, [x26, #12]
	val	x19
	cmp	w19, #27
	b.ne	1f
	msr	cntv_ctl_el0, xzr
	b	8f
1:	cmp	w19, #30
	b.ne	2f
	msr	cntp_ctl_el0, xzr
	adr	x0, nested
	ldr	x1, [x0]
	cbz	x1, 8f
	str	xzr, [x0]			// the other timer's, of a higher priority, is let in
	mrs	x0, elr_el1
	mrs	x1, spsr_el1
	stp	x0, x1, [sp, #-16]!
	msr	cntv_tval_el0, xzr
	mov	x0, #1
	msr	cntv_ctl_el0, x0
	ldr	w0, [x26, #0x14]		// the running priority
	bl	hex
	msr	daifclr, #2
	nop
	msr	daifset, #2
	ldr	w0, [x26, #0x14]
	bl	hex
	ldp	x0, x1, [sp], #16
	msr	elr_el1, x0
	msr	spsr_el1, x1
	b	8f
2:	cmp	w19, #33
	b.ne	8f
	str	wzr, [x27, #0x38]
8:	str	w19, [x26, #16]
	isb
	ldp	x19, x30, [sp], #16
	ret

	.ltorg
	.balign	8
nested:	.quad	0
