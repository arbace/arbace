# arm64 on the flat dialect (doc/core/SPEC.md §47.5): Z read after a call, which leaves the flags with no defined value here (no calling
# convention is taken for granted), so refused by the instruction and the flag. The processor keeps them.
# exit: 0
	.text
	.globl	_start
_start:
	cmp	x0, x0
	bl	leaf
	b.eq	1f
1:	mov	x0, #0
	mov	x8, #93
	svc	#0
leaf:	ret
