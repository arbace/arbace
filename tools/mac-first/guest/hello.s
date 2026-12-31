# The first guest on macOS: the console, loads from a device, PSCI, two debug registers, the virtual timer's interrupt through a GICv2, wfi.
# Each line is the same on a64m and on a real processor.
# with: lib/virt.s
# section-start: .text=0x40200000
# stdout: "hello at 0000000000000004\n"
# stdout: "loads 0000000000000090 ffffffffffffff90 00000000ffffff90\n"
# stdout: "psci 0000000000010001\n"
# stdout: "debug registers\n"
# stdout: "timer 000000000000001b 0000000000000005 0000000000000001 00000000000003ff\n"
# stdout: "end\n"
	.globl	_start
	.text
	// x25 the distributor, x26 the processor's interface, x24 how many interrupts came
_start:	bl	v_init
	adr	x0, n0
	bl	say
	mrs	x0, currentel
	bl	hex
	bl	nl

	adr	x0, n1
	bl	say
	mov	x20, #0x09000000
	ldrb	w0, [x20, #0x18]
	bl	hex
	ldrsb	x0, [x20, #0x18]
	bl	hex
	ldrsb	w0, [x20, #0x18]
	bl	hex
	bl	nl

	adr	x0, n2
	bl	say
	mov	x0, #0x84000000
	hvc	#0
	bl	hex
	bl	nl

	msr	osdlr_el1, xzr			// what Linux does first with them; how the monitor is asked stands in its report
	msr	oslar_el1, xzr
	isb
	mrs	x0, oslsr_el1
	adr	x0, n3
	bl	say

	mov	x25, #0x08000000
	add	x26, x25, #0x10000
	mov	w0, #1
	str	w0, [x25]
	str	w0, [x26]
	mov	w0, #0xf0
	str	w0, [x26, #4]
	mov	w0, #0x08000000			// 27
	str	w0, [x25, #0x100]
	adr	x0, took
	adr	x1, hook
	str	x0, [x1]
	mov	x24, #0
	adr	x0, n4
	bl	say
	mrs	x23, cntfrq_el0
	mrs	x22, cntvct_el0
	lsr	x0, x23, #10			// about a millisecond
	msr	cntv_tval_el0, x0
	mov	x0, #1
	msr	cntv_ctl_el0, x0
	isb
1:	wfi					// interrupts are masked: until the timer's condition holds
	mrs	x0, cntv_ctl_el0
	tbz	x0, #2, 1b
	msr	daifclr, #2
2:	cbnz	x24, 3f				// a second at most
	isb
	mrs	x0, cntvct_el0
	sub	x0, x0, x22
	cmp	x0, x23
	b.lo	2b
3:	msr	daifset, #2
	adr	x1, seen
	ldr	x0, [x1]
	bl	hex				// the vector: 5, an interrupt with the kernel's own stack
	mov	x0, x24
	bl	hex
	ldr	w0, [x26, #12]			// nothing waits
	bl	hex
	bl	nl
	b	finish

took:	stp	x0, x30, [sp, #-16]!
	ldr	w0, [x26, #12]
	bl	hex				// 27
	msr	cntv_ctl_el0, xzr
	isb
	str	w0, [x26, #16]
	add	x24, x24, #1
	ldp	x0, x30, [sp], #16
	ret

n0:	.asciz	"hello at"
n1:	.asciz	"loads"
n2:	.asciz	"psci"
n3:	.asciz	"debug registers\n"
n4:	.asciz	"timer"
