# arm64 on the flat dialect (doc/core/SPEC.md §47.10; CRS23 arm64-diff, a reader's shape): a case reached by the switch's jump and by the
# fall through of the case before it. A place a switch's table leads to has the jump's paths in as well as its own: here the jump's
# (x10 = tc) and the fall through's (x10 = tq) differ, so the inner table is unknown, the switch refused and the jump traps. Before, the
# fall through's alone was taken (tq), a wrong address, caught only by the trap. The processor reaches .LB by the jump: +4.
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
tq:	.byte	0x7f, 0x7f
