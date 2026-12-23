# arm64 on the flat dialect (doc/core/SPEC.md §47.10; CRS23 arm64-diff, a reader's shape): an address unknown at a switch's load is never
# guessed, the switch is refused and the jump traps (mach-flat-arm64.edn: [:traps ...]); the processor ends as its exit says.
# a case body that writes the table's register before the loop's next turn (a reader's shape): the second turn's table is unknown at
# the load (the loop's head joins tc and tq), so the switch is refused; the processor runs turn 0 by tc (+2), turn 1 by tq (+1)
# exit: 3
# judge: cpu
	.text
	.globl	_start
_start:	mov	w19, #0
	mov	x20, #0
	adr	x10, tc
1:	cmp	x20, #1
	b.hi	9f
	ldrb	w9, [x10, x20]
	adr	x8, .Lc
	add	x8, x8, x9, lsl #2
	br	x8
.Lc:	add	w19, w19, #1
	b	2f
	add	w19, w19, #2
	adr	x10, tq
2:	add	x20, x20, #1
	b	1b
9:	mov	w0, w19
	mov	x8, #93
	svc	#0
	.section .rodata
tc:	.byte	2, 2
tq:	.byte	0, 0
