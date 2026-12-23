# arm64 on the flat dialect (doc/core/SPEC.md §47.10; CRS23 arm64-diff, a reader's shape): an address unknown at a switch's load is never
# guessed, the switch is refused and the jump traps (mach-flat-arm64.edn: [:traps ...]); the processor ends as its exit says.
# a table reached on one path, an unrelated adr into the same register on another, both joining before the load (a reader's shape):
# the paths disagree, so the table is unknown there and the switch refused; the processor takes the first path
# exit: 2
# judge: cpu
	.text
	.globl	_start
_start:	mov	w19, #0
	mov	x20, #0
	mov	x21, #0
	cbnz	x21, 1f
	adr	x10, tc
	b	2f
1:	adr	x10, tq
2:	ldrb	w9, [x10, x20]
	adr	x8, .Lc
	add	x8, x8, x9, lsl #2
	br	x8
.Lc:	add	w19, w19, #1
	b	3f
	add	w19, w19, #2
3:	mov	w0, w19
	mov	x8, #93
	svc	#0
	.section .rodata
tc:	.byte	2, 0
tq:	.byte	0x7f, 0x7f
