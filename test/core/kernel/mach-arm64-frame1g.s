# asm-large-1225 (doc/core/SPEC.md §46.10): a mapping of 1 GiB, then a frame of 9 MiB: Linux's mappings lie 128 MiB or more below the stack's top, some 120 MiB below its limit of 8 MiB, and the store
# faults; crt put the mapping right under the stack (PlaceLarge, the highest room below MapBase) and the store went into it, the run ending 0
# exit: 139
	.text
	.globl	_start
_start:	mov	x0, #0
	mov	x1, #0x40000000
	mov	x2, #3
	mov	x3, #0x22
	mov	x4, #-1
	mov	x5, #0
	mov	x8, #222
	svc	#0
	mov	x9, #0x900000
	sub	sp, sp, x9
	str	xzr, [sp]
	mov	x0, #0
	mov	x8, #93
	svc	#0
