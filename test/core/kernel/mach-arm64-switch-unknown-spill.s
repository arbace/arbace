# arm64 on the flat dialect (doc/core/SPEC.md §47.10; CRS23 arm64-diff, a reader's shape): an address unknown at a switch's load is never
# guessed, the switch is refused and the jump traps (mach-flat-arm64.edn: [:traps ...]); the processor ends as its exit says.
# the table's address spilled to the stack and loaded again before the load (a reader's shape): unknown, refused, never guessed
# exit: 2
# judge: cpu
	.text
	.globl	_start
_start:	mov	w19, #0
	mov	x20, #0
	adr	x10, tc
	str	x10, [sp, #-16]!
	mov	x10, #0
	ldr	x10, [sp], #16
	ldrb	w9, [x10, x20]
	adr	x8, .Lc
	add	x8, x8, x9, lsl #2
	br	x8
.Lc:	add	w19, w19, #1
	b	2f
	add	w19, w19, #2
2:	mov	w0, w19
	mov	x8, #93
	svc	#0
	.section .rodata
tc:	.byte	2, 0
