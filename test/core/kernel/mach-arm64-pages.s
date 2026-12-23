# CRS23 row 12 (doc/core/SPEC.md §44.6): the permissions together: a page made read-only and read, one with none answers write's EFAULT and is given them back, one given back that mprotect answers ENOMEM, the page before it read-only after all, an atomic addition into it: this processor ends with 139
# exit: 139
	.text
	.globl	_start
_start:	mov	x19, #1
	mov	x0, #0
	mov	x1, #0x3000
	mov	x2, #3
	mov	x3, #0x22
	mov	x4, #-1
	mov	x5, #0
	mov	x8, #222
	svc	#0
	mov	x20, x0
	mov	x9, #42
	str	x9, [x20]
	mov	x0, x20			// page 0 read-only, still read
	mov	x1, #0x1000
	mov	x2, #1
	mov	x8, #226
	svc	#0
	cbnz	x0, fail
	ldr	x9, [x20]
	cmp	x9, #42
	b.ne	fail
	mov	x19, #2			// page 1 with no permission: write(2) from it is EFAULT
	add	x21, x20, #0x1000
	mov	x0, x21
	mov	x1, #0x1000
	mov	x2, #0
	mov	x8, #226
	svc	#0
	cbnz	x0, fail
	mov	x0, #1
	mov	x1, x21
	mov	x2, #8
	mov	x8, #64
	svc	#0
	cmn	x0, #14
	b.ne	fail
	mov	x19, #3			// given its permissions back, written and read
	mov	x0, x21
	mov	x1, #0x1000
	mov	x2, #3
	mov	x8, #226
	svc	#0
	cbnz	x0, fail
	str	x21, [x21, #8]
	ldr	x9, [x21, #8]
	cmp	x9, x21
	b.ne	fail
	mov	x19, #4			// page 2 given back: pages 1 and 2 are ENOMEM, and page 1 read-only
	add	x0, x21, #0x1000
	mov	x1, #0x1000
	mov	x8, #215
	svc	#0
	cbnz	x0, fail
	mov	x0, x21
	mov	x1, #0x2000
	mov	x2, #1
	mov	x8, #226
	svc	#0
	cmn	x0, #12
	b.ne	fail
	mov	x19, #5
	mov	x9, #1
	ldadd	x9, xzr, [x21]
	mov	x0, #0
	mov	x8, #93
	svc	#0
fail:	mov	x0, x19
	mov	x8, #93
	svc	#0
