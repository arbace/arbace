# a64i's program (emu-shared-atomics-1225): madvise and mremap of a file's mappings are the host's. A file of 12288 bytes, 'a' at 10, 'b' at 4106, 'c' at
# 8202, mapped shared (s) and private (v). MADV_DONTNEED of a private page written gives the file's byte back, the descriptor closed or not (3-5; zeros
# before); MADV_FREE of either is EINVAL (6, 7; 0 before); MADV_REMOVE of the private one EACCES (8), of the shared one a hole: 0 in the mapping and in
# the file, the next page kept (9-12; nothing done before); mremap of the shared one to its own size and to 5000 bytes keeps it in place, the third page
# gone (13-17; ENOMEM before). The exit status 0, or the number of the step that failed. Its control: EMU_INJECT=private, the shared one private.
# lockstep: none (a64i's lockstep has a copy of a shared file's bytes)
# exit: 0
	.text
	.globl	_start
_start:
	mov	x19, #1
	mov	x0, #-100
	adrp	x1, name
	add	x1, x1, :lo12:name
	mov	x2, #578
	mov	x3, #384
	mov	x8, #56
	svc	#0
	tbnz	x0, #63, fail
	mov	x20, x0
	mov	x0, #0
	add	x0, x0, x20
	mov	x1, #12288
	mov	x8, #46
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x0, #0
	add	x0, x0, x20
	adrp	x1, abc
	add	x1, x1, :lo12:abc
	mov	x2, #1
	mov	x3, #10
	mov	x8, #68
	svc	#0
	cmp	x0, #1
	b.ne	fail
	mov	x0, #0
	add	x0, x0, x20
	adrp	x1, abc1
	add	x1, x1, :lo12:abc1
	mov	x2, #1
	mov	x3, #4106
	mov	x8, #68
	svc	#0
	cmp	x0, #1
	b.ne	fail
	mov	x0, #0
	add	x0, x0, x20
	adrp	x1, abc2
	add	x1, x1, :lo12:abc2
	mov	x2, #1
	mov	x3, #8202
	mov	x8, #68
	svc	#0
	cmp	x0, #1
	b.ne	fail
	mov	x19, #2
	mov	x0, #0
	mov	x1, #12288
	mov	x2, #3
	mov	x3, #1
	mov	x4, #0
	add	x4, x4, x20
	mov	x5, #0
	mov	x8, #222
	svc	#0
	tbnz	x0, #63, fail
	mov	x21, x0
	mov	x0, #0
	mov	x1, #12288
	mov	x2, #3
	mov	x3, #2
	mov	x4, #0
	add	x4, x4, x20
	mov	x5, #0
	mov	x8, #222
	svc	#0
	tbnz	x0, #63, fail
	mov	x22, x0
	// 3-5: MADV_DONTNEED of the private one, its first two pages written
	mov	x19, #3
	mov	x9, #10
	mov	w10, #120
	strb	w10, [x22, x9]
	mov	x9, #4106
	mov	w10, #121
	strb	w10, [x22, x9]
	mov	x0, #0
	add	x0, x0, x22
	mov	x1, #4096
	mov	x2, #4
	mov	x8, #233
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x9, #10
	ldrb	w10, [x22, x9]
	cmp	w10, #97
	b.ne	fail
	mov	x19, #4
	mov	x9, #4106
	ldrb	w10, [x22, x9]
	cmp	w10, #121
	b.ne	fail
	mov	x9, #4106
	ldrb	w10, [x21, x9]
	cmp	w10, #98
	b.ne	fail
	mov	x19, #5
	mov	x0, #0
	add	x0, x0, x20
	mov	x8, #57
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x0, #0
	add	x0, x0, x22
	mov	x1, #12288
	mov	x2, #4
	mov	x8, #233
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x9, #4106
	ldrb	w10, [x22, x9]
	cmp	w10, #98
	b.ne	fail
	mov	x0, #-100
	adrp	x1, name
	add	x1, x1, :lo12:name
	mov	x2, #2
	mov	x3, #0
	mov	x8, #56
	svc	#0
	tbnz	x0, #63, fail
	mov	x20, x0
	// 6-8: MADV_FREE of both, MADV_REMOVE of the private one
	mov	x19, #6
	mov	x0, #0
	add	x0, x0, x21
	mov	x1, #4096
	mov	x2, #8
	mov	x8, #233
	svc	#0
	cmn	x0, #22
	b.ne	fail
	mov	x19, #7
	mov	x0, #0
	add	x0, x0, x22
	mov	x1, #4096
	mov	x2, #8
	mov	x8, #233
	svc	#0
	cmn	x0, #22
	b.ne	fail
	mov	x19, #8
	mov	x0, #0
	add	x0, x0, x22
	mov	x1, #4096
	mov	x2, #9
	mov	x8, #233
	svc	#0
	cmn	x0, #13
	b.ne	fail
	// 9-12: MADV_REMOVE of the shared one's first page
	mov	x19, #9
	mov	x0, #0
	add	x0, x0, x21
	mov	x1, #4096
	mov	x2, #9
	mov	x8, #233
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x19, #10
	mov	x9, #10
	ldrb	w10, [x21, x9]
	cmp	w10, #0
	b.ne	fail
	mov	x19, #11
	mov	x0, #0
	add	x0, x0, x20
	adrp	x1, buf
	add	x1, x1, :lo12:buf
	mov	x2, #1
	mov	x3, #10
	mov	x8, #67
	svc	#0
	cmp	x0, #1
	b.ne	fail
	ldrb	w10, [x1]
	cmp	w10, #0
	b.ne	fail
	mov	x19, #12
	mov	x0, #0
	add	x0, x0, x20
	adrp	x1, buf
	add	x1, x1, :lo12:buf
	mov	x2, #1
	mov	x3, #4106
	mov	x8, #67
	svc	#0
	cmp	x0, #1
	b.ne	fail
	ldrb	w10, [x1]
	cmp	w10, #98
	b.ne	fail
	mov	x9, #4106
	ldrb	w10, [x21, x9]
	cmp	w10, #98
	b.ne	fail
	// 13-17: mremap in place, the same size and a smaller one
	mov	x19, #13
	mov	x0, #0
	add	x0, x0, x21
	mov	x1, #12288
	mov	x2, #12288
	mov	x3, #0
	mov	x8, #216
	svc	#0
	cmp	x0, x21
	b.ne	fail
	mov	x9, #8202
	ldrb	w10, [x21, x9]
	cmp	w10, #99
	b.ne	fail
	mov	x19, #14
	mov	x0, #0
	add	x0, x0, x21
	mov	x1, #12288
	mov	x2, #5000
	mov	x3, #0
	mov	x8, #216
	svc	#0
	cmp	x0, x21
	b.ne	fail
	mov	x19, #15
	mov	x9, #4107
	mov	w10, #113
	strb	w10, [x21, x9]
	mov	x0, #0
	add	x0, x0, x20
	adrp	x1, buf
	add	x1, x1, :lo12:buf
	mov	x2, #1
	mov	x3, #4107
	mov	x8, #67
	svc	#0
	cmp	x0, #1
	b.ne	fail
	ldrb	w10, [x1]
	cmp	w10, #113
	b.ne	fail
	mov	x19, #16
	mov	x0, #0
	add	x0, x0, x20
	mov	x1, #8192
	add	x1, x1, x21
	mov	x2, #1
	mov	x3, #0
	mov	x8, #67
	svc	#0
	cmn	x0, #14
	b.ne	fail
	mov	x19, #17
	mov	x0, #0
	add	x0, x0, x21
	mov	x1, #12288
	mov	x2, #0
	mov	x3, #0
	mov	x8, #216
	svc	#0
	cmn	x0, #22
	b.ne	fail
	mov	x19, #18
	mov	x0, #-100
	adrp	x1, name
	add	x1, x1, :lo12:name
	mov	x2, #0
	mov	x8, #35
	svc	#0
	cmp	x0, #0
	b.ne	fail
	mov	x19, #0
fail:	mov	x0, x19
	mov	x8, #94
	svc	#0

	.data
name:	.asciz	"linux-file-advice.tmp"
abc:	.byte	97
abc1:	.byte	98
abc2:	.byte	99
buf:	.byte	0
