# crs23-fpcr-1223 (doc/core/SPEC.md §47.13): a new thread starts with its parent's FPCR, as Linux's copy of the fpsimd state gives it. The
# parent sets RMode to RP (towards plus infinity) and makes a thread as musl's pthread_create makes it; the thread reads FPCR and divides
# 1 by 3, which RP rounds up (0x3fd5555555555556, to nearest ...5555); the parent waits on ctid by futex. The status 0, or the failing step's
# exit: 0
	.text
	.globl	_start
_start:	mov	x19, #1			// 1: clone; the parent gets the child's id
	mov	x9, #0x400000
	msr	fpcr, x9
	mov	x0, #0x0f00
	movk	x0, #0x3d, lsl #16
	adrp	x1, stktop
	add	x1, x1, :lo12:stktop
	adrp	x2, ptid
	add	x2, x2, :lo12:ptid
	adrp	x3, tlsblk
	add	x3, x3, :lo12:tlsblk
	adrp	x4, ctid
	add	x4, x4, :lo12:ctid
	mov	w9, #1
	str	w9, [x4]
	mov	x8, #220
	svc	#0
	cbz	x0, child
	tbnz	x0, #63, fail
wait:	adrp	x0, ctid
	add	x0, x0, :lo12:ctid
	ldr	w2, [x0]
	cbz	w2, 3f
	mov	x1, #0
	mov	x3, #0
	mov	x8, #98
	svc	#0
	b	wait
3:	mov	x19, #2			// 2: the thread's FPCR, RP; 3: its quotient, rounded up
	adrp	x9, cmode
	ldr	x10, [x9, :lo12:cmode]
	mov	x11, #0x400000
	cmp	x10, x11
	b.ne	fail
	mov	x19, #3
	adrp	x9, cquot
	ldr	x10, [x9, :lo12:cquot]
	mov	x11, #0x5556
	movk	x11, #0x5555, lsl #16
	movk	x11, #0x5555, lsl #32
	movk	x11, #0x3fd5, lsl #48
	cmp	x10, x11
	b.ne	fail
	mov	x0, #0
	mov	x8, #94
	svc	#0
fail:	mov	x0, x19
	mov	x8, #94
	svc	#0

child:	mrs	x10, fpcr
	adrp	x9, cmode
	str	x10, [x9, :lo12:cmode]
	fmov	d0, #1.0
	fmov	d1, #3.0
	fdiv	d2, d0, d1
	adrp	x9, cquot
	str	d2, [x9, :lo12:cquot]
	mov	x0, #0
	mov	x8, #93
	svc	#0

	.data
	.p2align	3
ptid:	.dword	0
ctid:	.dword	0
cmode:	.dword	0
cquot:	.dword	0
tlsblk:	.dword	0, 0
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
