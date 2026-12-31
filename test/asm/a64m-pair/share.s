# Two builds of one program, of our own writing, whose stack in the image lies in the same 16 KiB as its variables (doc/asm/KERNEL-EMU-SURVEY.md §8). A line that begins with
# #LETTERS| is in the builds these letters name, #!LETTERS| in all but those (bin/repr-asm a64m-check). b is as a, with a longer frame; c gives another variable free;
# d the store before the dsb behind it, e stores another number.
# with: lib/virt.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:	bl	v_init
	mov	x19, sp
	adr	x10, tiny
	add	sp, x10, #128
	bl	work
	mov	sp, x19
	mov	x0, #0x0008			// SYSTEM_OFF
	movk	x0, #0x8400, lsl #16
	hvc	#0
	b	.
	.size	_start, .-_start

	.type	work, @function
work:	sub	sp, sp, #32
#b|	sub	sp, sp, #32
	stlr	xzr, [sp]			// of a frame: the instruction alone counts
	adr	x10, mine
#c|	adr	x10, yours
	stlr	xzr, [x10]
	adr	x10, word
#!e|	mov	w9, #1
#e|	mov	w9, #2
#!d|	str	w9, [x10]
	dsb	ish
#d|	str	w9, [x10]
	dsb	sy
#b|	add	sp, sp, #32
	add	sp, sp, #32
	ret
	.size	work, .-work
_etext:

	.data
	.p2align 12
	.type	tiny, @object
tiny:	.space	128
	.size	tiny, 128
	.type	mine, @object
mine:	.quad	0
	.size	mine, 8
	.type	yours, @object
yours:	.quad	0
	.size	yours, 8
	.type	word, @object
word:	.quad	0
	.size	word, 8
