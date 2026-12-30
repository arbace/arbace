# Two builds of one program for two processors, of our own writing, for `a64m compare --smp 2 --processor N` (doc/asm/KERNEL-EMU-SURVEY.md §8). A line that begins
# with #LETTERS| is in the builds these letters name (bin/repr-asm a64m-check):
#   a  the one; b  the other: a function more that is called, frames of other sizes, other numbers mixed into each processor's own pool, and another number
#      that processor 1 stores beside what a call of processor 0 stores, while that call runs
#   c  b, but processor 1 gives a function another number
#   d  b, but processor 1 gives its turn away once more
#   e  b, but the task calls a function less when it is back on processor 0
#   f  b, but a call that began on processor 0 stores another number when it goes on on processor 1 (told, not judged)
# A task begins two calls on processor 0, goes on on processor 1, where they end, and comes back.
# with: lib/virt.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext, __per_cpu_start, __per_cpu_end, __per_cpu_offset
	.text
_stext:
_start:	adr	x9, stack0
	mov	sp, x9
	adr	x9, __per_cpu_offset		// one after the other, with a store to a held variable between them
	mov	x10, #0x100
	str	x10, [x9]
	bl	stir0
	mov	x10, #0x200
	str	x10, [x9, #8]
	mov	x0, #0x0003			// CPU_ON
	movk	x0, #0xc400, lsl #16
	mov	x1, #1
	adr	x2, second
	mov	x3, #0
	hvc	#0
	adr	x0, main0
	adr	x1, context
	bl	swap				// the task's calls begin
	mov	w0, #1
	bl	post
	mov	w0, #2
	bl	await
	adr	x0, main0
	adr	x1, context
	bl	swap				// and it goes on here
	adr	x0, thing
	bl	fills
	mov	w0, #5
	bl	post
	adr	x9, step
1:	mrs	x0, cntvct_el0			// the last wait asks for the time alone: the turn ends by time
	ldar	w10, [x9]
	cmp	w10, #6
	b.lo	1b
	bl	finish

second:	adr	x9, stack1
	mov	sp, x9
	mov	w0, #1
	bl	await
	adr	x0, main1
	adr	x1, context
	bl	swap				// the task, in the midst of its calls
	mov	w0, #2
	bl	post
	bl	pokes
	bl	stir1
	adr	x9, pool
	ldr	w0, [x9, #0x200]		// the same in both, for it is held
#abde|	and	w0, w0, #255
#c|	mov	w0, #17
	bl	far
#d|	yield
	mov	w0, #5
	bl	await
	mov	w0, #6
	bl	post
1:	wfi
	b	1b

	.type	task, @function
task:	stp	x29, x30, [sp, #-16]!
#a|	sub	sp, sp, #32
	bl	outer
#a|	add	sp, sp, #32			// so the stack's height alone says here that outer is over, there not
	adr	x0, context
	adr	x1, main1
	bl	swap				// back to processor 0
#abcdf|	mov	w0, #3
#abcdf|	bl	far
	mov	w0, #4
	bl	far
	adr	x0, context
	adr	x1, main0
	bl	swap
	b	.
	.size	task, .-task

	.type	outer, @function
#a|outer:	stp	x29, x30, [sp, #-16]!
#bcdef|outer:	stp	x29, x30, [sp, #-96]!
	mov	w0, #1
	bl	far
#a|	adr	x0, context			// middle
#a|	adr	x1, main0
#a|	bl	swap
#a|	mov	w0, #2
#a|	bl	far
#bcdef|	bl	middle
#a|	ldp	x29, x30, [sp], #16
#bcdef|	ldp	x29, x30, [sp], #96
#abcde|	mov	w9, #5				// on processor 1 by now
#f|	mov	w9, #6
	adr	x10, moved
	str	w9, [x10]
	ret
	.size	outer, .-outer
#bcdef|	.type	middle, @function
#bcdef|middle:	stp	x29, x30, [sp, #-64]!
#bcdef|	adr	x0, context
#bcdef|	adr	x1, main0
#bcdef|	bl	swap				// processor 0 gives the task away
#bcdef|	mov	w0, #2
#bcdef|	bl	far				// on processor 1
#bcdef|	ldp	x29, x30, [sp], #64
#bcdef|	ret
#bcdef|	.size	middle, .-middle

	.type	fills, @function
fills:	stp	x29, x30, [sp, #-32]!
	str	x19, [sp, #16]
	mov	x19, x0
	mov	w9, #7
	str	w9, [x19]
	mov	w0, #3
	bl	post
	mov	w0, #4
	bl	await
	mov	w9, #8
	str	w9, [x19, #4]
	ldr	x19, [sp, #16]
	ldp	x29, x30, [sp], #32
	ret
	.size	fills, .-fills

	.type	pokes, @function
pokes:	stp	x29, x30, [sp, #-16]!
	mov	w0, #3
	bl	await
	adr	x9, thing
#a|	mov	w10, #0x11
#bcdef|	mov	w10, #0x22
	str	w10, [x9, #8]
	mov	w0, #4
	bl	post
	ldp	x29, x30, [sp], #16
	ret
	.size	pokes, .-pokes

// each processor's pool, at its own place
	.type	stir0, @function
stir0:	adr	x9, pool
#a|	mov	w10, #0x100
#bcdef|	mov	w10, #0x4000
	str	w10, [x9, #0x100]
	adr	x9, __per_cpu_offset
	ret
	.size	stir0, .-stir0
	.type	stir1, @function
stir1:	adr	x9, pool
#a|	mov	w10, #0x31
#bcdef|	mov	w10, #0x77
	str	w10, [x9, #0x200]
	ret
	.size	stir1, .-stir1

	.type	far, @function
far:	mov	w9, w0
	ret
	.size	far, .-far

	.type	swap, @function
swap:	stp	x29, x30, [sp, #-16]!		// x0 where to leave the stack's place, x1 where the other's is
	mov	x9, sp
	str	x9, [x0]
	ldr	x9, [x1]
	mov	sp, x9
	ldp	x29, x30, [sp], #16
	ret
	.size	swap, .-swap

post:	adr	x9, step
	stlr	w0, [x9]
	ret
await:	adr	x9, step
1:	ldar	w10, [x9]
	cmp	w10, w0
	b.hs	2f
	wfe
	b	1b
2:	ret
_etext:

	.data
	.balign	16
step:	.quad	0
context: .quad	begun
main0:	.quad	0
main1:	.quad	0
	.type	moved, @object
moved:	.quad	0
	.size	moved, 8
	.type	thing, @object
thing:	.quad	0, 0
	.size	thing, .-thing
	.balign	256
__per_cpu_start:
	.type	pool, @object
pool:	.quad	0
	.size	pool, .-pool
	.balign	256
__per_cpu_end:
	.space	1024				// the processors' own
	.type	__per_cpu_offset, @object
__per_cpu_offset: .quad	0, 0
	.size	__per_cpu_offset, .-__per_cpu_offset
	.balign	16384
	.space	16384
stack0:
	.space	16384
stack1:
	.space	16384 - 16
begun:	.quad	0, task
	.space	16
