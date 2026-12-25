# asm-large-1225 (doc/core/SPEC.md §46.10): a mapping of 1 GiB, never touched, given back: both succeed, as on Linux (its overcommit takes 1 GiB untouched)
# exit: 7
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
	tbnz	x0, #63, 1f
	mov	x1, #0x40000000
	mov	x8, #215
	svc	#0
	cbnz	x0, 1f
	mov	x0, #7
	mov	x8, #93
	svc	#0
1:	mov	x0, #1
	mov	x8, #93
	svc	#0
