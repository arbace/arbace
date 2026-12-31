# Two builds of one program, of our own writing, with a stack of 4 KiB in memory that is no variable, beside which other things lie in the same 16 KiB
# (doc/asm/KERNEL-EMU-SURVEY.md §8). A line that begins with #LETTERS| is in the builds these letters name, #!LETTERS| in all but those (bin/repr-asm a64m-check).
#   a, b  the same, by longer code in b
#   c     another number beside the stack, by code that runs on it
#   d     another number on the stack when nothing runs there any longer, by code on another
#   e     an address of the stack is stored before a `dsb`, not behind it
#   f     the address of a string without a name, likewise
# with: lib/virt.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext
	.set	SMALL, 0x44001000
	.text
_stext:
	.type	_start, @function
_start:	bl	v_init
	mov	x19, sp
	ldr	x9, =SMALL+4096
	mov	sp, x9
	bl	inner
	mov	sp, x19
	bl	later
	bl	tell
	mov	x0, #0x0008			// SYSTEM_OFF
	movk	x0, #0x8400, lsl #16
	hvc	#0
	b	.
	.size	_start, .-_start

	.type	inner, @function
inner:	stp	x29, x30, [sp, #-32]!
	ldr	x9, =SMALL+4096+64
	mov	x10, #5
#c|	mov	x10, #7
#b|	nop
	str	x10, [x9]
	ldp	x29, x30, [sp], #32
	ret
	.size	inner, .-inner

	.type	later, @function
later:	ldr	x9, =SMALL+128
	mov	x10, #5
#d|	mov	x10, #7
	str	x10, [x9]
	ret
	.size	later, .-later

	.type	tell, @function
tell:	stp	x29, x30, [sp, #-32]!
	ldr	x9, =top
	mov	x10, sp
	adr	x11, .Ltext
#e|	str	x10, [x9]
#f|	str	x11, [x9, #8]
	dsb	ish
#!e|	str	x10, [x9]
#!f|	str	x11, [x9, #8]
	dsb	ish
	ldp	x29, x30, [sp], #32
	ret
	.size	tell, .-tell
	.ltorg
_etext:

	.section .rodata.str,"aMS",@progbits,1
.Lfirst:	.string	"first"
.Ltext:	.string	"text"

	.data
	.balign	4096
	.type	top, @object
top:	.space	16
	.size	top, 16
