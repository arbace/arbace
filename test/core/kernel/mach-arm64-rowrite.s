# CRS23 row 12 (doc/core/SPEC.md §44.6): a page mmap gives readable alone, read and then written: this processor ends with 139
# exit: 139
	.text
	.globl	_start
_start:	mov	x19, #1
	mov	x0, #0
	mov	x1, #0x1000
	mov	x2, #1
	mov	x3, #0x22
	mov	x4, #-1
	mov	x5, #0
	mov	x8, #222
	svc	#0
	mov	x20, x0
	ldr	x9, [x20]
	cbnz	x9, fail
	str	x20, [x20, #8]
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x19
	mov	x8, #93
	svc	#0
