# Two builds of one program, of our own writing, that differ where a function's result and the bytes it left in the memory don't say it (doc/asm/KERNEL-EMU-SURVEY.md
# §8, "What a judge does not see"). A line that begins with #LETTERS| is in the builds these letters name (bin/repr-asm a64m-check); test/asm/x86m-pair/unsaid.s:
#   a, b  the same: another register, a frame of another size
#   c     a function that goes round for good, where a's goes on
#   e     another value in a register of the processor's
#   f     another value in a device's memory
#   g     a lock that is not taken: 1 and then 0 stored in a, nothing here
#   h     a store behind the first thing given, as far as a's behind the second
#   i     the end: the machine begins anew, where a's is off
#   j     the address of another thing of the frame, given and stored (told, not judged)
#   k     the lock is the variable's other half
# with: lib/virt.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:	bl	v_init
	bl	work
	bl	mask
	bl	raise
	bl	outer
	bl	last
#abcefghjk|	mov	x0, #0x0008			// SYSTEM_OFF
#i|	mov	x0, #0x0009			// SYSTEM_RESET
	movk	x0, #0x8400, lsl #16
	hvc	#0
	b	.
	.size	_start, .-_start

	.type	work, @function
work:	mov	w9, #1
	adr	x10, done
	str	w9, [x10]
#c|1:	b	1b
	ret
	.size	work, .-work

	.type	mask, @function
mask:
#abcfghijk|	mov	x9, #0x5000
#e|	mov	x9, #0x6000
	msr	tpidr_el1, x9
	mov	x10, #0x08000000		// the distributor
#abceghijk|	mov	w9, #0xa0
#f|	mov	w9, #0xb0
#acefghijk|	str	w9, [x10, #0x420]
#b|	add	x11, x10, #0x420
#b|	str	w9, [x11]
	ret
	.size	mask, .-mask

	.type	raise, @function
raise:	adr	x10, lock
#abcefhij|	mov	w9, #1
#k|	mov	w9, #1
#abcefhij|	str	w9, [x10]
#k|	str	w9, [x10, #4]
	ldr	w9, [x10, #8]
	add	w9, w9, #1
	str	w9, [x10, #8]
#abcefhij|	str	wzr, [x10]
#k|	str	wzr, [x10, #4]
	ret
	.size	raise, .-raise

// a thing of 8 bytes and one of 16, which in the builds but h lies right behind it
	.type	outer, @function
outer:
#acefghijk|	sub	sp, sp, #0x90
#b|	sub	sp, sp, #0xb0
	str	x30, [sp, #0x80]
	stp	xzr, xzr, [sp, #0x28]
	str	xzr, [sp, #0x48]
	mov	x9, #1
	str	x9, [sp, #0x50]
	str	x9, [sp, #0x60]
	add	x0, sp, #0x20
#abcefgijk|	add	x1, sp, #0x28
#h|	add	x1, sp, #0x40
	bl	fill
#abcefghik|	add	x0, sp, #0x50
#j|	add	x0, sp, #0x60
	bl	hang
	ldr	x30, [sp, #0x80]
#acefghijk|	add	sp, sp, #0x90
#b|	add	sp, sp, #0xb0
	ret
	.size	outer, .-outer
	.type	fill, @function
fill:	mov	x9, #7
#abcefgijk|	str	x9, [x1, #8]
#h|	str	x9, [x0, #16]
	ret
	.size	fill, .-fill
	.type	hang, @function
hang:	adr	x9, waiter
	str	x0, [x9]
	ret
	.size	hang, .-hang

	.type	last, @function
last:	ret
	.size	last, .-last
_etext:

	.data
	.p2align 3
	.type	done, @object
done:	.quad	0
	.size	done, 8
	.type	lock, @object
lock:	.quad	0
	.size	lock, 8
	.type	number, @object
number:	.quad	0
	.size	number, 8
	.type	waiter, @object
waiter:	.quad	0
	.size	waiter, 8
