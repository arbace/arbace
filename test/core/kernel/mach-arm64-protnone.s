# CRS23 row 12 (doc/core/SPEC.md §44.6): a page written, then mprotect takes every permission away, then read: this processor ends with 139
# exit: 139
	.text
	.globl	_start
_start:	mov	x19, #1
	mov	x0, #0
	mov	x1, #0x1000
	mov	x2, #3
	mov	x3, #0x22
	mov	x4, #-1
	mov	x5, #0
	mov	x8, #222
	svc	#0
	mov	x20, x0
	str	x20, [x20]
	mov	x0, x20
	mov	x1, #0x1000
	mov	x2, #0
	mov	x8, #226
	svc	#0
	cbnz	x0, fail
	ldr	x9, [x20]
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x19
	mov	x8, #93
	svc	#0
