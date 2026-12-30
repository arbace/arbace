# Two builds of one program, of our own writing, for `a64m compare --units` (doc/asm/KERNEL-EMU-SURVEY.md, KE4 and §8): of one compiler that makes small
# functions part of their callers within a unit, and of one that makes none so. nest.units says which function is of which unit. A line that begins with
# #LETTERS| is in the builds these letters name (bin/repr-asm a64m-check):
#   a  the one; b  the other: every function of the source called, a number of bits counted by a function, not known, a walk of a table that has other
#      entries there, a mark of the assembler's behind a prefix at a function, a literal by another name, and some 2^25 instructions more before the time is asked for
#   c  b, but a function that is part of its caller in a gives another number to one of another unit
#   d  b, but one of its calls, which two levels are part of in a, is not made
#   f  b, but a function of the same unit, which both have, leaves another number
#   g  b, but a call is made by that function's caller, behind it, not by itself
#   h  b, but the count of bits is one too great
#   i  b, but a function is told a place one instruction behind the one it returns to
#   j  b, but the walk is not made
#   k  b, but a function that both have returns another number
#   l  b, but a number begins at another one, which both raise by one
#   m  b, but a function that is given one which begins with the place of a jump returns another number
#   n  b, but a function that is told where its caller returns to, the place of a jump, returns another number
# with: lib/virt.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext
	.text
_stext:
_start:	adr	x9, stack
	mov	sp, x9
	bl	top
	bl	nl
	bl	finish
// unit one
	.type	top, @function
top:	stp	x29, x30, [sp, #-16]!
#a|	mov	w0, #6				// small(5)
#a|	bl	far
#bcdfghijklmn|	mov	w0, #5
#bcdfghijklmn|	bl	small
	adr	x0, thing
	bl	gather
#g|	mov	w0, #7
#g|	bl	far
	bl	far				// what gather gave
#a|	mov	w0, #9				// middle: small(8), small(10)
#a|	bl	far
#a|	mov	w0, #11
#a|	bl	far
#bcdfghijklmn|	bl	middle
#a|	mov	w0, #3				// the bits of 0x70, a number the compiler knows
#bcdfghijklmn|	mov	w0, #0x70
#bcdfghijklmn|	bl	weigh
	bl	far
	bl	tell
	adr	x0, blob+8
	adr	x1, blob_end
#abcdfghiklmn|	bl	patch
	bl	ring				// in b the place of a jump lies where it returns to, and it tells that place on
back:	nop
	bl	flip
	bl	bump				// behind calls passed over, where one run's number may be behind the other's
	adr	x0, knot			// a function that begins with the place of a jump: this is no call for a jump label
	bl	look
	bl	__pi_early
	adr	x0, lit				// a literal's place, whose name each compiler makes
	bl	who
#bcdfghijklmn|	mov	w9, #0x1000000			// as long as slower code takes, and nothing asked: the time stands still meanwhile
#bcdfghijklmn|1:	subs	w9, w9, #1
#bcdfghijklmn|	b.ne	1b
	mrs	x0, cntvct_el0
	bl	far
	ldp	x29, x30, [sp], #16
	ret
	.size	top, .-top
#bcdfghijklmn|	.type	small, @function
#bcdfghijklmn|small:	stp	x29, x30, [sp, #-16]!
#bcdfghijklmn|	add	w0, w0, #1
#c|	add	w0, w0, #1
#bcdfghijklmn|	bl	far
#bcdfghijklmn|	ldp	x29, x30, [sp], #16
#bcdfghijklmn|	ret
#bcdfghijklmn|	.size	small, .-small
#bcdfghijklmn|	.type	middle, @function
#bcdfghijklmn|middle:	stp	x29, x30, [sp, #-16]!
#bcdfghijklmn|	mov	w0, #8
#bcdfghijklmn|	bl	small
#bcdfghijklmn|	mov	w0, #10
#bcfghijklmn|	bl	small
#bcdfghijklmn|	ldp	x29, x30, [sp], #16
#bcdfghijklmn|	ret
#bcdfghijklmn|	.size	middle, .-middle
	.type	gather, @function
gather:	stp	x29, x30, [sp, #-16]!
	mov	w1, #7
#f|	mov	w1, #8
	str	w1, [x0, #4]
	mov	w0, #7
#abcdfhijklmn|	bl	far
	mov	w0, #3
#k|	mov	w0, #4
	ldp	x29, x30, [sp], #16
	ret
	.size	gather, .-gather
	.type	tell, @function
#a|tell:	b	tale
#bcdfghijklmn|tell:	stp	x29, x30, [sp, #-16]!
#bcdfghijklmn|	bl	tale
#bcdfghijklmn|	ldp	x29, x30, [sp], #16
#bcdfghijklmn|	ret
	.size	tell, .-tell
	.type	tale, @function
tale:	mov	x0, x30				// the place it returns to
#i|	add	x0, x0, #4
	stp	x29, x30, [sp, #-16]!
	bl	who
	ldp	x29, x30, [sp], #16
	ret
	.size	tale, .-tale
// unit two
	.type	far, @function
far:	adr	x1, seen_far
	str	w0, [x1]
	ret
	.size	far, .-far
	.type	weigh, @function
weigh:	mov	w1, w0				// the bits counted one by one
	mov	w0, #0
1:	cbz	w1, 2f
	sub	w2, w1, #1
	and	w1, w1, w2
	add	w0, w0, #1
	b	1b
2:
#h|	add	w0, w0, #1
	ret
	.size	weigh, .-weigh
	.type	who, @function
who:	adr	x1, seen_who
	str	x0, [x1]
	ret
	.size	who, .-who
	.type	patch, @function
patch:	stp	x29, x30, [sp, #-32]!
	stp	x19, x20, [sp, #16]
	mov	x19, x0
	mov	x20, x1
1:	cmp	x19, x20
	b.hs	2f
	ldr	w0, [x19]
	bl	far
	adr	x1, blob
	ldr	w2, [x1]
	add	w2, w2, #1
	str	w2, [x1]
	add	x19, x19, #8
	b	1b
2:	ldp	x19, x20, [sp, #16]
	ldp	x29, x30, [sp], #32
	ret
	.size	patch, .-patch
	.type	flip, @function
flip:	stp	x29, x30, [sp, #-32]!		// the jump at each place of the key's is put in
	str	x19, [sp, #16]
	adr	x19, __start___jump_table
1:	adr	x1, __stop___jump_table
	cmp	x19, x1
	b.hs	2f
	mov	x0, x19
	mov	w1, #1
	bl	turn
	add	x19, x19, #16
	b	1b
2:	ldr	x19, [sp, #16]
	ldp	x29, x30, [sp], #32
	ret
	.size	flip, .-flip
	.type	turn, @function
turn:	ldrsw	x1, [x0]
	add	x1, x1, x0
	mov	w2, #0x14000000
	orr	w2, w2, #1			// b to the next
	str	w2, [x1]
	ret
	.size	turn, .-turn
	.type	knot, @function
knot:	nop
	nop
#bcdfghijklmn|	nop
	ret
	.size	knot, .-knot
	.type	ring, @function
ring:	mov	x0, x30
	b	tone
	.size	ring, .-ring
	.type	tone, @function
tone:	mov	w0, #1
#n|	mov	w0, #2
	ret
	.size	tone, .-tone
	.type	look, @function
look:	mov	w0, #1
#m|	mov	w0, #2
	ret
	.size	look, .-look
	.type	bump, @function
bump:	adr	x1, users
	ldr	w0, [x1]
	add	w0, w0, #1
	str	w0, [x1]
	ret
	.size	bump, .-bump
	.type	__pi_early, @function
#bcdfghijklmn|__pi_$x:					// a mark of the assembler's, with the prefix the start's code gets, is no name
__pi_early:
	ret
	.size	__pi_early, .-__pi_early
_etext:	brk	#0				// or what is linked behind would begin there
	.data
	.p2align 3
	.type	blob, @object
blob:	.quad	0
#a|	.quad	1, 2, 3
#bcdfghijklmn|	.quad	4, 5
blob_end:
	.size	blob, .-blob
	.type	thing, @object
thing:	.quad	0, 0
	.size	thing, .-thing
#bcdfghijklmn|	.quad	0, 0			// so names begins elsewhere, and leads to another place
names:	.quad	seen_who+8, seen_far+8
lit:
#a|	.type	__compound_literal.3, @object
#a|__compound_literal.3: .quad names, 1
#a|	.size	__compound_literal.3, 16
#bcdfghijklmn|	.type	clit.7, @object
#bcdfghijklmn|clit.7:	.quad	names, 1
#bcdfghijklmn|	.size	clit.7, 16
	.globl	__start___jump_table, __stop___jump_table
	.p2align 3
__start___jump_table:				// the place, where it jumps, its key
	.long	knot-., knot-.
	.quad	switch-.
#bcdfghijklmn|	.long	knot+8-., knot-.
#bcdfghijklmn|	.quad	switch-.
#bcdfghijklmn|	.long	back-., knot-.
#bcdfghijklmn|	.quad	switch-.
	.long	knot+4-., knot-.
	.quad	switch-.
__stop___jump_table:
	.quad	0
	.type	switch, @object
switch:	.quad	0
	.size	switch, .-switch
	.type	users, @object
#abcdfghijkmn|users:	.quad	5
#l|users:	.quad	6
	.size	users, .-users
	.type	seen_far, @object
seen_far: .quad	0
	.size	seen_far, .-seen_far
	.type	seen_who, @object
seen_who: .quad	0
	.size	seen_who, .-seen_who
	.p2align 14
	.skip	16384
stack:
