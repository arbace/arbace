# arm64 on the flat dialect (doc/core/SPEC.md §47.5): a call through a register, to a place only the memory says. What one of the functions
# there writes and the one called leaves alone is still the caller's: x20 is 5 after `leaves`, though `writes` sets it (riscv64's
# mach-riscv64-through.s, §44.6).
# exit: 5
# judge: cpu
	.text
	.globl	_start
_start:
	adrp	x19, table
	add	x19, x19, :lo12:table
	ldr	x19, [x19]
	mov	x20, #5
	blr	x19
	mov	x0, x20
	mov	x8, #94
	svc	#0
	.globl	leaves, writes
leaves:	add	x1, x1, x1
	ret
writes:	mov	x20, #9
	ret
	.data
	.p2align 3
table:	.xword	leaves, writes
