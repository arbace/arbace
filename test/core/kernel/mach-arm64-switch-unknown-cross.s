# arm64 on the flat dialect (doc/core/SPEC.md §47.10; CRS23 arm64-diff, a reader's shape, as gcc's .cold parts do): a place of f reached
# only by a branch from another function g. A place another function falls or branches to knows nothing, so the inner table is unknown,
# the switch refused and the jump traps. Before, it was handed f's jumps' state (x10 = tc) though g leaves x10 = tq. The processor: +4.
# exit: 4
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	mov	w19, #0
	mov	x20, #1
	bl	f
	mov	w0, w19
	mov	x8, #93
	svc	#0
	.globl	f
	.type	f,@function
f:	adr	x10, tc
	ldrb	w9, [x10, x20]
	adr	x8, .Lc
	add	x8, x8, x9, lsl #2
	br	x8
.Lc:	b	g
	ret
.LP:	mov	x21, #0
	cmp	x21, #1
	b.hi	.Ld
	ldrb	w9, [x10, x21]
	adr	x8, .Ld
	add	x8, x8, x9, lsl #2
	br	x8
.Ld:	add	w19, w19, #2
	ret
	add	w19, w19, #4
	ret
	.globl	g
	.type	g,@function
g:	adr	x10, tq
	b	.LP
	.section .rodata
tc:	.byte	1, 0
tq:	.byte	2, 2
