# Two processors (doc/asm/KERNEL-EMU-SURVEY.md §8), of our own writing: the second started by the firmware, a lock, the interrupts they send each other, a
# page changed by one and read by the other, each one's own timer, the mark of a load-exclusive, and the second one off. Processor 0 alone writes; they go by steps
# (`step`), so the transcript is one whatever their order in time is.
# with: lib/virt.s lib/mmu.s
# section-start: .text=0x40200000
# smp: 2
# stdout: "off 0000000000000001\n"
# stdout: "none fffffffffffffffe\n"
# stdout: "on 0000000000000000\n"
# stdout: "again fffffffffffffffc\n"
# stdout: "which 0000000080000001 0000000000001234\n"
# stdout: "sum 0000000000000020\n"
# stdout: "page 0000000000001111 0000000000002222\n"
# stdout: "sent 0000000000000405 0000000000000003\n"
# stdout: "timer 000000000000001b\n"
# stdout: "mark 0000000000000001\n"
# stdout: "gone 0000000000000001\n"
# stdout: "end\n"
	.globl	_start
	.text
_start:	bl	v_init
	bl	mmu_on
	adr	x9, irq
	adr	x10, hook
	str	x9, [x10]
	bl	gic
	adr	x0, s_off
	mov	x1, #1
	bl	affinity
	adr	x0, s_none			// a processor that isn't there
	mov	x1, #7
	bl	turnon
	adr	x0, s_on
	mov	x1, #1
	bl	turnon
	mov	w0, #1
	bl	await
	adr	x0, s_again
	mov	x1, #1
	bl	turnon
	adr	x0, s_which
	bl	say
	adr	x9, told
	ldp	x0, x1, [x9]
	bl	hex
	mov	x0, x1
	bl	hex
	bl	nl

	mov	w0, #2				// both add under the lock
	bl	post
	bl	adds
	mov	w0, #3
	bl	await
	adr	x0, s_sum
	adr	x9, sum
	ldr	x1, [x9]
	bl	tell

	mov	x0, #1				// the page as processor 1 has read it, then another one there
	ldr	x1, =0x0040000000000703
	adr	x2, one
	orr	x1, x1, x2
	bl	put
	mov	w0, #4
	bl	post
	mov	w0, #5
	bl	await
	mov	x0, #1
	mov	x1, #0
	bl	put
	mov	x0, #1
	ldr	x1, =0x0040000000000703
	adr	x2, two
	orr	x1, x1, x2
	bl	put
	mov	w0, #6
	bl	post
	mov	w0, #7
	bl	await
	adr	x0, s_page
	bl	say
	adr	x9, told
	ldp	x0, x1, [x9]
	bl	hex
	mov	x0, x1
	bl	hex
	bl	nl

	msr	daifclr, #2			// an interrupt to processor 1, which sends one to all others
	ldr	x9, =0x08000f00
	ldr	w1, =0x00020003
	str	w1, [x9]
1:	adr	x9, got
	ldr	x0, [x9]
	cmn	x0, #1
	b.ne	2f
	wfi
	b	1b
2:	msr	daifset, #2
	mov	w0, #9
	bl	await
	adr	x0, s_sent
	bl	say
	adr	x9, got
	ldp	x0, x1, [x9]
	bl	hex
	mov	x0, x1
	bl	hex
	bl	nl

	mov	w0, #10				// processor 1's own timer
	bl	post
	mov	w0, #11
	bl	await
	adr	x0, s_timer
	adr	x9, got
	ldr	x1, [x9, #8]
	bl	tell

	adr	x9, cell			// the mark: processor 1 writes the cell between the two
	mov	w0, #12
	ldxr	x20, [x9]
	bl	post
	mov	w0, #13
	bl	await
	adr	x9, cell
	add	x21, x20, #1
	stxr	w22, x21, [x9]
	adr	x0, s_mark
	mov	w1, w22
	bl	tell

	mov	w0, #14
	bl	post
1:	mov	x0, #0x0004			// AFFINITY_INFO until it is off
	movk	x0, #0xc400, lsl #16
	mov	x1, #1
	mov	x2, #0
	hvc	#0
	cmp	x0, #1
	b.eq	2f
	yield
	b	1b
2:	adr	x0, s_gone
	mov	x1, #1
	bl	affinity
	bl	finish

// processor 1, translation off, with a stack of its own
second:	mov	x19, x0
	adr	x9, vectors
	msr	vbar_el1, x9
	adr	x9, stack2
	mov	sp, x9
	isb
	bl	mmu_on
	bl	gic
	mrs	x0, mpidr_el1
	adr	x9, told
	stp	x0, x19, [x9]
	mov	w0, #1
	bl	post
	mov	w0, #2
	bl	await
	bl	adds
	mov	w0, #3
	bl	post
	mov	w0, #4
	bl	await
	ldr	x9, =0xffff000000001000
	ldr	x20, [x9]
	mov	w0, #5
	bl	post
	mov	w0, #6
	bl	await
	ldr	x9, =0xffff000000001000
	ldr	x21, [x9]
	adr	x9, told
	stp	x20, x21, [x9]
	mov	w0, #7
	bl	post
	msr	daifclr, #2
1:	adr	x9, got
	ldr	x0, [x9, #8]
	cmn	x0, #1
	b.ne	2f
	wfi
	b	1b
2:	msr	daifset, #2
	mov	w0, #9
	bl	post
	mov	w0, #10
	bl	await
	mov	x0, #-1
	adr	x9, got
	str	x0, [x9, #8]
	mrs	x0, cntvct_el0
	add	x0, x0, #1000
	msr	cntv_cval_el0, x0
	mov	x0, #1
	msr	cntv_ctl_el0, x0
	isb
	msr	daifclr, #2
1:	adr	x9, got
	ldr	x0, [x9, #8]
	cmn	x0, #1
	b.ne	2f
	wfi
	b	1b
2:	msr	daifset, #2
	mov	w0, #11
	bl	post
	mov	w0, #12
	bl	await
	adr	x9, cell
	ldr	x0, [x9]
	add	x1, x0, #7
	str	x1, [x9]
	mov	w0, #13
	bl	post
	mov	w0, #14
	bl	await
	mov	x0, #0x0002			// CPU_OFF
	movk	x0, #0x8400, lsl #16
	hvc	#0
	b	.

// w0: the step reached; and waited for. Neither changes more than x9 to x11
post:	adr	x9, step
	stlr	w0, [x9]
	dsb	ish
	sev
	ret
await:	adr	x9, step
1:	ldar	w10, [x9]
	cmp	w10, w0
	b.hs	2f
	wfe
	b	1b
2:	ret

// 16 times one more, the turn given away between the load and the store, under the lock
adds:	mov	w12, #16
1:	adr	x9, lock
	mov	w11, #1
2:	ldaxr	w10, [x9]
	cbz	w10, 3f
	wfe
	b	2b
3:	stxr	w10, w11, [x9]
	cbnz	w10, 2b
	adr	x13, sum
	ldr	x14, [x13]
	yield
	add	x14, x14, #1
	str	x14, [x13]
	stlr	wzr, [x9]
	sev
	yield
	subs	w12, w12, #1
	b.ne	1b
	ret

gic:	ldr	x9, =0x08000000			// the distributor on, the software's interrupts and the timer's enabled, every priority let pass
	mov	w10, #1
	str	w10, [x9]
	ldr	w10, =0x0800ffff
	str	w10, [x9, #0x100]
	ldr	x9, =0x08010000
	mov	w10, #0xf0
	str	w10, [x9, #4]
	mov	w10, #1
	str	w10, [x9]
	ret

irq:	ldr	x9, =0x08010000
	ldr	w0, [x9, #0xc]
	mrs	x1, mpidr_el1
	and	x1, x1, #1
	adr	x10, got
	str	x0, [x10, x1, lsl #3]
	and	w2, w0, #0x3ff
	cmp	w2, #27
	b.ne	1f
	msr	cntv_ctl_el0, xzr
	isb
1:	str	w0, [x9, #0x10]
	cmp	w2, #3
	b.ne	2f
	ldr	x9, =0x08000f00			// 5 to all but itself
	ldr	w1, =0x01000005
	str	w1, [x9]
2:	ret

// x0 the line's word, x1 a number
tell:	stp	x29, x30, [sp, #-16]!
	bl	say
	mov	x0, x1
	bl	hex
	bl	nl
	ldp	x29, x30, [sp], #16
	ret
// x0 the line's word, x1 the processor
affinity:
	stp	x29, x30, [sp, #-16]!
	bl	say
	mov	x0, #0x0004
	movk	x0, #0xc400, lsl #16
	mov	x2, #0
	hvc	#0
	bl	hex
	bl	nl
	ldp	x29, x30, [sp], #16
	ret
turnon:	stp	x29, x30, [sp, #-16]!
	bl	say
	mov	x0, #0x0003
	movk	x0, #0xc400, lsl #16
	adr	x2, second
	mov	x3, #0x1234
	hvc	#0
	bl	hex
	bl	nl
	ldp	x29, x30, [sp], #16
	ret
	.ltorg
s_off:	.asciz	"off"
s_none:	.asciz	"none"
s_on:	.asciz	"on"
s_again: .asciz	"again"
s_which: .asciz	"which"
s_sum:	.asciz	"sum"
s_page:	.asciz	"page"
s_sent:	.asciz	"sent"
s_timer: .asciz	"timer"
s_mark:	.asciz	"mark"
s_gone:	.asciz	"gone"
	.balign	16
step:	.word	0
	.balign	64
lock:	.word	0
	.balign	64
sum:	.quad	0
told:	.quad	0, 0
got:	.quad	-1, -1
	.balign	64
cell:	.quad	5
	.balign	4096
one:	.quad	0x1111
	.balign	4096
two:	.quad	0x2222
	.balign	4096
	.space	4096
stack2:
