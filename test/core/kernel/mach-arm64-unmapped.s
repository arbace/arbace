# CRS23 row 12 (doc/core/SPEC.md §44.6): mprotect of a page munmap gave back, alone and after a mapped one: ENOMEM, the page before the hole made read-only all the same; then written: this processor ends with 139
# exit: 139
	.text
	.globl	_start
_start:	mov	x19, #1
	mov	x0, #0
	mov	x1, #0x2000
	mov	x2, #3
	mov	x3, #0x22
	mov	x4, #-1
	mov	x5, #0
	mov	x8, #222
	svc	#0
	mov	x20, x0
	add	x0, x20, #0x1000
	mov	x1, #0x1000
	mov	x8, #215
	svc	#0
	cbnz	x0, fail
	mov	x19, #2			// the hole alone
	add	x0, x20, #0x1000
	mov	x1, #0x1000
	mov	x2, #1
	mov	x8, #226
	svc	#0
	cmn	x0, #12
	b.ne	fail
	mov	x19, #3			// the page and the hole
	mov	x0, x20
	mov	x1, #0x2000
	mov	x2, #1
	mov	x8, #226
	svc	#0
	cmn	x0, #12
	b.ne	fail
	mov	x19, #4			// the page is read-only
	str	x20, [x20]
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x19
	mov	x8, #93
	svc	#0
