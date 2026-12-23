# arm64 on the flat dialect (doc/core/SPEC.md §47.5; CRS23 arm64-diff): a switch's table found by the address its register holds at the
# load, on every path in (run.ae's arm64-addresses), not by the adr nearest before it in the text. The table's adr is before the loop, as
# clang hoists it; another adr into the same register lies between it and the load in the text, on a path that leaves the loop and never
# reaches the load. The entries are bytes, words from the base (`add x8, x8, x9, lsl #2`).
# Entries: index 0 the third case (+4), 1 the first (+1), 2 the second (+2): 7
# exit: 7
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	mov	w19, #0
	mov	x20, #0
	mov	x21, #0
	adr	x10, tc
1:	cmp	x20, #2
	b.hi	2f
	cbnz	x21, 4f
	b	5f
4:	adr	x10, tq
	b	2f
5:	ldrb	w9, [x10, x20]
	adr	x8, .Lb
	add	x8, x8, x9, lsl #2
	br	x8
.Lb:	add	w19, w19, #1
	b	9f
	add	w19, w19, #2
	b	9f
	add	w19, w19, #4
9:	add	x20, x20, #1
	b	1b
2:	mov	w0, w19
	mov	x8, #93
	svc	#0
	.section .rodata
# tc: the entries in words from .Lb (0 the first case, 2 the second, 4 the third); tq: entries past the function's end
tc:	.byte	4, 0, 2
tq:	.byte	0x7f, 0x7f, 0x7f
