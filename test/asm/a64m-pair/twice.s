# Two builds of one program, of our own writing, that make the same calls in the same order (doc/asm/KERNEL-EMU-SURVEY.md §8). A line that begins with #LETTERS| is in the
# builds these letters name (bin/repr-asm a64m-check). In a the compiler put the rest of find into a part, which find calls; in b find is one function, and work has a
# call of kind more, on a way that isn't gone. So behind find a is in the part, b in kind, and one step brings either to a call that the other makes too. c is b without
# the last call of kind that was made.
# with: lib/virt.s
# section-start: .text=0x40200000
	.globl	_start, _stext, _etext
	.text
_stext:
	.type	_start, @function
_start:	bl	v_init
	mov	x20, #0
	bl	work
	mov	x0, #0x0008			// SYSTEM_OFF
	movk	x0, #0x8400, lsl #16
	hvc	#0
	b	.
	.size	_start, .-_start

	.type	work, @function
work:	mov	x19, x30
	bl	find
	bl	kind
	bl	find
	bl	kind
#bc|	cbnz	x20, 1f
	bl	kind
#ab|	bl	kind
	bl	room
	ret	x19
#bc|1:	bl	kind
#bc|	bl	kind
#bc|	bl	kind
#bc|	ret	x19
	.size	work, .-work

	.type	find, @function
find:	mov	x0, #4
#a|	mov	x21, x30
#a|	bl	find.part.0
#a|	ret	x21
#a|	.size	find, .-find
#a|	.type	find.part.0, @function
#a|find.part.0:
	add	x0, x0, #1
	ret
#a|	.size	find.part.0, .-find.part.0
#bc|	.size	find, .-find

	.type	kind, @function
kind:	mov	x0, #2
	ret
	.size	kind, .-kind

	.type	room, @function
room:	mov	x0, #3
	ret
	.size	room, .-room
_etext:
