# arm64 on the flat dialect (doc/core/SPEC.md §47.10; CRS23 arm64-diff, the reading of 121776a2fb, a51b's u-cross2): unknown-cross with
# tq = (1, 1), so the old guess (f's jumps' state, x10 = tc = 1, 0) holds the real case (.Ld+4, ret): a flow that hands a place another
# function branches to the state of f's own paths runs it (exit 0, the control :foreign-ignored); the rule refuses the switch and the jump traps.
# exit: 0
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
tq:	.byte	1, 1
