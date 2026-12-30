# a64m's small kernels' common part (doc/asm/KERNEL-EMU-SURVEY.md §8), of our own writing; linked by the programs that name it
# (`# with: lib/virt.s`). The state on entry: EL1 with SP_EL1, translation off, every interrupt masked, at 0x40200000. The console is the
# PL011 at 0x09000000, whose physical address stays mapped as it is by every program that turns translation on.
#   v_init             the vectors and the stacks. Every handler notes the exception in `seen`, calls `hook` when that is not 0, and goes on at
#                      `resume` when that is not 0 (which it empties), else where it was (after a brk: at the instruction behind it)
#   say(x0)            a string on the console, up to its 0
#   hex(x0)            a space and 16 digits
#   nl                 a line's end
#   note               the last exception: which of the 16 vectors, ESR, SPSR, and FAR for an abort; then `seen` is empty
#   finish             the line "end", then the machine off (PSCI)
# say, hex, nl and note keep every register but x30 and the flags; a handler keeps all.
	.text
	.globl	v_init, say, hex, nl, note, finish, seen, hook, resume, vectors, stack1
v_init:
	adr	x9, vectors
	msr	vbar_el1, x9
	adr	x9, stack1
	mov	sp, x9
	adr	x9, seen
	mov	x10, #-1
	str	x10, [x9]
	isb
	ret

say:	stp	x0, x1, [sp, #-32]!
	stp	x2, x3, [sp, #16]
	mov	x2, #0x09000000
1:	ldrb	w1, [x0], #1
	cbz	w1, 2f
	str	w1, [x2]
	b	1b
2:	ldp	x2, x3, [sp, #16]
	ldp	x0, x1, [sp], #32
	ret

nl:	stp	x0, x1, [sp, #-16]!
	mov	x0, #0x09000000
	mov	w1, #10
	str	w1, [x0]
	ldp	x0, x1, [sp], #16
	ret

hex:	stp	x0, x1, [sp, #-32]!
	stp	x2, x3, [sp, #16]
	mov	x2, #0x09000000
	mov	w1, #32
	str	w1, [x2]
	mov	x3, #60
1:	lsr	x1, x0, x3
	and	x1, x1, #15
	cmp	x1, #10
	add	x1, x1, #48
	b.lo	2f
	add	x1, x1, #39
2:	str	w1, [x2]
	subs	x3, x3, #4
	b.pl	1b
	ldp	x2, x3, [sp, #16]
	ldp	x0, x1, [sp], #32
	ret

note:	stp	x0, x1, [sp, #-32]!
	stp	x2, x30, [sp, #16]
	adr	x1, seen
	ldr	x0, [x1]
	bl	hex
	ldr	x0, [x1, #8]
	bl	hex
	lsr	x2, x0, #26
	ldr	x0, [x1, #16]
	bl	hex
	cmp	x2, #0x20			// the aborts, 0x20 0x21 0x24 0x25, and the program counter's alignment have an address
	b.lo	1f
	cmp	x2, #0x25
	b.hi	1f
	ldr	x0, [x1, #24]
	bl	hex
1:	bl	nl
	mov	x0, #-1
	str	x0, [x1]
	ldp	x2, x30, [sp, #16]
	ldp	x0, x1, [sp], #32
	ret

finish:	adr	x0, 1f
	bl	say
	mov	x0, #0x0008
	movk	x0, #0x8400, lsl #16		// SYSTEM_OFF
	hvc	#0
	b	.
1:	.asciz	"end\n"

	.balign	2048
vectors:
	.set	i, 0
	.rept	16
	.balign	128
	stp	x9, x10, [sp, #-16]!
	mov	x9, #i
	b	common
	.set	i, i + 1
	.endr

common:	stp	x0, x1, [sp, #-32]!
	stp	x2, x30, [sp, #16]
	adr	x10, seen
	str	x9, [x10]
	mrs	x9, esr_el1
	str	x9, [x10, #8]
	mrs	x9, spsr_el1
	str	x9, [x10, #16]
	mrs	x9, far_el1
	str	x9, [x10, #24]
	mrs	x9, elr_el1
	str	x9, [x10, #32]
	adr	x9, hook
	ldr	x9, [x9]
	cbz	x9, 1f
	blr	x9
1:	adr	x9, resume
	ldr	x10, [x9]
	cbz	x10, 2f
	str	xzr, [x9]
	msr	elr_el1, x10
	b	3f
2:	mrs	x9, esr_el1
	lsr	x9, x9, #26
	cmp	x9, #0x3c
	b.ne	3f
	mrs	x9, elr_el1
	add	x9, x9, #4
	msr	elr_el1, x9
3:	ldp	x2, x30, [sp, #16]
	ldp	x0, x1, [sp], #32
	ldp	x9, x10, [sp], #16
	eret

	.balign	16
seen:	.quad	-1, 0, 0, 0, 0			// the vector, ESR, SPSR, FAR, ELR
hook:	.quad	0
resume:	.quad	0
	.balign	16
	.space	4096
stack1:
