# arm64 on the flat dialect (doc/core/SPEC.md §47.10; CRS23 arm64-diff, the reading of 121776a2fb, a51b's u-fallcase2): unknown-fallcase
# with tq = (2, 2), so the fall through's guess (tq) holds the real case: a flow that stops after its first round, before the case's
# jump edge is added, runs it (exit 4, the control :cases-once); the rule refuses the switch and the jump traps.
# exit: 4
# judge: cpu
	.text
	.globl	_start
_start:	mov	w19, #0
	mov	x20, #0
	adr	x10, tc
	ldrb	w9, [x10, x20]
	adr	x8, .Lc
	add	x8, x8, x9, lsl #2
	br	x8
.Lc:	adr	x10, tq
	add	w19, w19, #1
.LB:	mov	x21, #0
	ldrb	w9, [x10, x21]
	adr	x8, .Ld
	add	x8, x8, x9, lsl #2
	br	x8
.Ld:	add	w19, w19, #2
	b	9f
	add	w19, w19, #4
	b	9f
9:	mov	w0, w19
	mov	x8, #93
	svc	#0
	.section .rodata
tc:	.byte	2, 0
tq:	.byte	2, 2
