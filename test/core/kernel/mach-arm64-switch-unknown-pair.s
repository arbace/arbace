# arm64 on the flat dialect (doc/core/SPEC.md §47.10; CRS23 arm64-diff, the reading of 121776a2fb, a51b's N1, F4's class): the switch's table
# register written by an instruction's second out, LDXP's Rt2 (x10 = tq, read from slot). A flow that forgets only the first operand (the
# control :writes-first) keeps x10 = tc, whose cases hold the real one (.Ld+8), and runs it; the rule takes every general register among the
# decoder's outs of the record, so the table is unknown, the switch refused and the jump traps. The processor: +4.
# exit: 4
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	mov	w19, #0
	mov	x20, #1
	adr	x10, tc
	adrp	x12, slot
	add	x12, x12, :lo12:slot
	ldxp	x9, x10, [x12]
	clrex
	ldrb	w9, [x10, x20]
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
	.data
	.p2align	4
slot:	.dword	0, tq
	.section .rodata
tc:	.byte	2, 0
tq:	.byte	2, 2
