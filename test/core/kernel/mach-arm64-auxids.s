# c-silent-2-1223 (doc/core/SPEC.md §44.12): mach-amd64-auxids's twin: the auxiliary vector's AT_UID, AT_EUID, AT_GID and AT_EGID are what
# getuid, geteuid, getgid and getegid (174 to 177) answer, and AT_SECURE whether an effective one differs. Lowered with Linux's start (the
# table's :linux-start). The exit's bits: 1 the uid, 2 the euid, 4 the gid, 8 the egid, 16 AT_SECURE; 32 one of the five not in the vector.
# exit: 0
	.text
	.globl	_start
_start:	mov	x19, sp
	ldr	x20, [x19]
	add	x21, x19, x20, lsl #3
	add	x21, x21, #16
1:	ldr	x0, [x21], #8
	cbnz	x0, 1b
	mov	x22, #-1
	mov	x23, #-1
	mov	x24, #-1
	mov	x25, #-1
	mov	x26, #-1
next:	ldp	x0, x1, [x21], #16
	cbz	x0, ask
	cmp	x0, #11
	csel	x22, x1, x22, eq
	cmp	x0, #12
	csel	x23, x1, x23, eq
	cmp	x0, #13
	csel	x24, x1, x24, eq
	cmp	x0, #14
	csel	x25, x1, x25, eq
	cmp	x0, #23
	csel	x26, x1, x26, eq
	b	next
ask:	mov	x27, #0
	orr	x9, x22, x23
	orr	x9, x9, x24
	orr	x9, x9, x25
	orr	x9, x9, x26
	tbz	x9, #63, 1f
	orr	x27, x27, #32
1:	mov	x8, #174
	svc	#0
	mov	x19, x0
	cmp	x0, x22
	b.eq	2f
	orr	x27, x27, #1
2:	mov	x8, #175
	svc	#0
	mov	x20, x0
	cmp	x0, x23
	b.eq	3f
	orr	x27, x27, #2
3:	mov	x8, #176
	svc	#0
	mov	x21, x0
	cmp	x0, x24
	b.eq	4f
	orr	x27, x27, #4
4:	mov	x8, #177
	svc	#0
	mov	x28, x0
	cmp	x0, x25
	b.eq	5f
	orr	x27, x27, #8
5:	eor	x9, x19, x20
	eor	x10, x21, x28
	orr	x9, x9, x10
	cmp	x9, #0
	cset	x9, ne
	cmp	x9, x26
	b.eq	6f
	orr	x27, x27, #16
6:	mov	x0, x27
	mov	x8, #93
	svc	#0
