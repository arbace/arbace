# CRS23 row 12 (doc/core/SPEC.md §44.6): mach-arm64-noexec.s by a number that memory holds: this processor ends with 139
# exit: 139
	.text
	.globl	_start
_start:	mov	x19, #1
	adrp	x0, _start
	and	x0, x0, #-4096
	mov	x1, #0x1000
	mov	x2, #1
	adrp	x9, number
	ldr	x8, [x9, :lo12:number]
	svc	#0
	cbnz	x0, fail
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x19
	mov	x8, #93
	svc	#0
	.data
	.p2align	3
number:	.xword	226
