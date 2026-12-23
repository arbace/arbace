# A static program for arm64 on the flat dialect (doc/core/SPEC.md §47.5): a literal load of each width (ldr of w, x, sw, s, d and q,
# and prfm), each compared with the words it names, then adr back and forward into a block, each place compared with adrp and add's
# and jumped to by br. adr's and the literals' operand is the place's address whole (§47.2): a lowering that adds pc to it again reads
# another place, or goes to no function. A step that differs writes its letter (a for 1, ...) and the program goes on; the status is
# the count of those that differed
# exit: 0
# stdout: ""
# judge: cpu
	.text
	.globl	_start
_start:
	mov	x21, #0
	// 1: ldr w of a literal, zero-extended
	mov	x19, #1
	mov	x1, #-1
	ldr	w1, lw
	movz	x2, #0xcdef
	movk	x2, #0x89ab, lsl #16
	cmp	x1, x2
	b.eq	1f
	bl	note
	// 2: ldr x
1:	mov	x19, #2
	ldr	x1, lx
	movz	x2, #0xcdef
	movk	x2, #0x89ab, lsl #16
	movk	x2, #0x4567, lsl #32
	movk	x2, #0x0123, lsl #48
	cmp	x1, x2
	b.eq	1f
	bl	note
	// 3: ldrsw, sign-extended
1:	mov	x19, #3
	ldrsw	x1, lsw
	movz	x2, #0x0001
	movk	x2, #0x8000, lsl #16
	movk	x2, #0xffff, lsl #32
	movk	x2, #0xffff, lsl #48
	cmp	x1, x2
	b.eq	1f
	bl	note
	// 4: ldr s
1:	mov	x19, #4
	ldr	s4, ls
	fmov	w1, s4
	movz	w2, #0x3fc0, lsl #16
	cmp	w1, w2
	b.eq	1f
	bl	note
	// 5: ldr d
1:	mov	x19, #5
	ldr	d5, ld
	fmov	x1, d5
	movz	x2, #0x3ff8, lsl #48
	cmp	x1, x2
	b.eq	1f
	bl	note
	// 6: ldr q, both halves (stored, read back as x)
1:	mov	x19, #6
	ldr	q6, lq
	adrp	x9, buf
	add	x9, x9, :lo12:buf
	str	q6, [x9]
	ldr	x1, [x9]
	movz	x2, #0x1111
	movk	x2, #0x2222, lsl #16
	movk	x2, #0x3333, lsl #32
	movk	x2, #0x4444, lsl #48
	ldr	x3, [x9, #8]
	movz	x4, #0x5555
	movk	x4, #0x6666, lsl #16
	movk	x4, #0x7777, lsl #32
	movk	x4, #0x0888, lsl #48
	cmp	x1, x2
	ccmp	x3, x4, #0, eq
	b.eq	1f
	bl	note
	// 7: prfm of a literal: a hint, nothing changed
1:	mov	x19, #7
	prfm	pldl1keep, lw
	// 8: adr back: the place adrp and add give
	mov	x19, #8
	b	2f
back:
	mov	x20, #7
	b	3f
2:	adr	x0, back
	adrp	x1, back
	add	x1, x1, :lo12:back
	cmp	x0, x1
	b.eq	1f
	bl	note
	// 9: and br to it runs that block
1:	mov	x19, #9
	mov	x20, #0
	adr	x0, back
	br	x0
3:	cmp	x20, #7
	b.eq	4f
	bl	note
	// 10: adr forward
4:	mov	x19, #10
	adr	x0, fwd
	adrp	x1, fwd
	add	x1, x1, :lo12:fwd
	cmp	x0, x1
	b.eq	1f
	bl	note
	// 11: and br to it
1:	mov	x19, #11
	mov	x20, #0
	br	x0
	bl	note
fwd:
	mov	x0, x21
	mov	x8, #93
	svc	#0

	// the step x19 differed: its letter written, the count x21 one more
note:
	adrp	x10, out
	add	x10, x10, :lo12:out
	add	w11, w19, #0x60
	strb	w11, [x10]
	mov	x0, #1
	mov	x1, x10
	mov	x2, #1
	mov	x8, #64
	svc	#0
	add	x21, x21, #1
	ret

	.p2align	4
lq:	.xword	0x4444333322221111, 0x0888777766665555
lx:	.xword	0x0123456789abcdef
ld:	.xword	0x3ff8000000000000
lw:	.word	0x89abcdef
lsw:	.word	0x80000001
ls:	.word	0x3fc00000

	.data
	.p2align	4
buf:
	.xword	0, 0
out:
	.byte	0
