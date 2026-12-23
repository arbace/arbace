# arm64 on the flat dialect (doc/core/SPEC.md §44.6, mach-speed-1223): a place a jump through a register may land on starts from nothing
# known, whatever its paths in say: the store at .Lland checks SP's alignment again, two checks in the text (:counts; the control
# :checks-landing, one). The place is only the data's: a word of it is its address
# exit: 4
# judge: cpu
	.text
	.globl	_start
	.type	_start,@function
_start:	sub	sp, sp, #16
	mov	x1, #4
	str	x1, [sp]
	adrp	x9, place
	add	x9, x9, :lo12:place
	ldr	x10, [x9]
	br	x10
.Lland:	str	x1, [sp]
	ldr	x0, [sp]
	add	sp, sp, #16
	mov	x8, #93
	svc	#0
	.size	_start, .-_start
	.data
	.p2align 3
place:	.xword	.Lland
