# mach-auxv-1223 (doc/core/SPEC.md §44.12): the auxiliary vector a static executable finds after its environment, read as musl's start
# reads it. Lowered with Linux's start (the table's :linux-start), the vector after argv's and the environment's ends. Each entry of the
# kinds the lowering puts is printed in its order, one line: its kind, and its value where it is no address of the stack (AT_HWCAP masked
# to the bits the table has meanings for, FP ASIMD ATOMICS; the euid and the egid as their difference from the uid and the gid; AT_PHDR
# and AT_ENTRY are the executable's own addresses, the same on every run; AT_RANDOM and AT_EXECFN, the stack's, the kind alone). Run
# with an argument, it prints the other kinds too (the processor's own, for the pack): their values except AT_SYSINFO_EHDR's,
# AT_PLATFORM's and AT_BASE_PLATFORM's, addresses.
# Without the vector (the start before mach-auxv), the first entry read is AT_NULL: "0" alone.
# exit: 0
# stdout: "10 103\n6 1000\n11 64\n3 200040\n4 38\n5 5\n7 0\n8 0\n9 210158\nb\nc 0\nd\ne 0\n17 0\n19\n1f\n0\n"
	.text
	.globl	_start
_start:	mov	x19, sp
	ldr	x20, [x19]
	add	x21, x19, x20, lsl #3
	add	x21, x21, #16
1:	ldr	x0, [x21], #8
	cbnz	x0, 1b
	cmp	x20, #1
	cset	x22, gt
	adrp	x27, buf
	add	x27, x27, :lo12:buf
	mov	x25, #0
	mov	x26, #0
next:	ldp	x23, x24, [x21], #16
	cbz	x23, done
	cmp	x23, #16
	b.eq	hwcap
	cmp	x23, #25
	b.eq	kind
	cmp	x23, #31
	b.eq	kind
	cmp	x23, #11
	b.eq	uid
	cmp	x23, #12
	b.eq	euid
	cmp	x23, #13
	b.eq	gid
	cmp	x23, #14
	b.eq	egid
	cmp	x23, #3
	b.eq	value
	cmp	x23, #4
	b.eq	value
	cmp	x23, #5
	b.eq	value
	cmp	x23, #6
	b.eq	value
	cmp	x23, #7
	b.eq	value
	cmp	x23, #8
	b.eq	value
	cmp	x23, #9
	b.eq	value
	cmp	x23, #17
	b.eq	value
	cmp	x23, #23
	b.eq	value
	# another kind: printed only with an argument, its value unless it is an address
	cbz	x22, next
	cmp	x23, #33
	b.eq	kind
	cmp	x23, #15
	b.eq	kind
	cmp	x23, #24
	b.eq	kind
	b	value
hwcap:	mov	x9, #0x103
	and	x24, x24, x9
	b	value
uid:	mov	x25, x24
	b	kind
gid:	mov	x26, x24
	b	kind
euid:	eor	x24, x24, x25
	b	value
egid:	eor	x24, x24, x26
	b	value
value:	mov	x0, x23
	bl	hex
	mov	w9, #' '
	strb	w9, [x27], #1
	mov	x0, x24
	bl	hex
	b	nl
kind:	mov	x0, x23
	bl	hex
nl:	mov	w9, #10
	strb	w9, [x27], #1
	b	next
done:	mov	x0, #0
	bl	hex
	mov	w9, #10
	strb	w9, [x27], #1
	mov	x0, #1
	adrp	x1, buf
	add	x1, x1, :lo12:buf
	sub	x2, x27, x1
	mov	x8, #64
	svc	#0
	mov	x0, #0
	mov	x8, #93
	svc	#0
# hex: x0 in hexadecimal, no leading zeros, at x27
hex:	mov	x10, #60
	mov	x11, #0
2:	lsr	x12, x0, x10
	and	x12, x12, #15
	cbnz	x12, 3f
	cbnz	x11, 3f
	cbz	x10, 3f
	b	4f
3:	mov	x11, #1
	add	x13, x12, #'0'
	add	x14, x12, #('a' - 10)
	cmp	x12, #10
	csel	x13, x14, x13, ge
	strb	w13, [x27], #1
4:	subs	x10, x10, #4
	b.ge	2b
	ret
	.bss
	.balign	16
buf:	.zero	4096
