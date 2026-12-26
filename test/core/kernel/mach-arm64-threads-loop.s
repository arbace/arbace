# CRS23 row 36 (doc/core/SPEC.md §44.11): mach-arm64-threads-pair's third way in one function, with no call between any pair: another thread stores to the
# reserved word between LDAXR and STLXR, 32 times, while the parent waits by a loop of no call, so each STLXR must fail. 8191 calls before each pair move ci's
# count (20000 calls and backward branches) against the lowered text's (10000 backward branches), so that ci's switch comes first in some. The exit status: 1
# when an STLXR passed, 8 besides when the child's stores are not all there. Nothing is bounded, and no order of the threads changes the answer.
# exit: 0
	.text
	.globl	_start
_start:	mov	x0, #0x0f00		// CLONE_VM|FS|FILES|SIGHAND|THREAD|SYSVSEM
	movk	x0, #0x5, lsl #16
	adrp	x1, stktop
	add	x1, x1, :lo12:stktop
	mov	x2, #0
	mov	x3, #0
	mov	x4, #0
	mov	x8, #220
	svc	#0
	adrp	x23, shared
	add	x23, x23, :lo12:shared
	adrp	x24, go
	add	x24, x24, :lo12:go
	adrp	x25, done
	add	x25, x25, :lo12:done
	mov	x20, #1			// the pair's number
	cbz	x0, child
	mov	x19, #0
3:	mov	x0, #12
	bl	tree
	ldaxr	x9, [x23]
	add	x9, x9, #1
	str	x20, [x24]
1:	ldar	x10, [x25]
	cmp	x10, x20
	b.ne	1b
	stlxr	w11, x9, [x23]
	cbnz	w11, 2f
	mov	x19, #1
2:	add	x20, x20, #1
	cmp	x20, #33
	b.ne	3b
	ldr	x9, [x23]
	cmp	x9, #32
	b.eq	4f
	orr	x19, x19, #8
4:	mov	x0, x19
	mov	x8, #94
	svc	#0

child:	ldar	x10, [x24]
	cmp	x10, x20
	b.eq	6f
	mov	x8, #124
	svc	#0
	b	child
6:	ldaxr	x9, [x23]
	add	x9, x9, #1
	stlxr	w11, x9, [x23]
	cbnz	w11, 6b
	stlr	x20, [x25]
	add	x20, x20, #1
	cmp	x20, #33
	b.ne	child
	mov	x0, #0
	mov	x8, #93
	svc	#0

// tree: 2^(x0+1)-1 calls, itself one, and no backward branch; x0, x29 and x30 alone are written
tree:	cbz	x0, 1f
	stp	x29, x30, [sp, #-32]!
	sub	x0, x0, #1
	str	x0, [sp, #16]
	bl	tree
	ldr	x0, [sp, #16]
	bl	tree
	ldp	x29, x30, [sp], #32
1:	ret

	.data
	.p2align	3
shared:	.dword	0
go:	.dword	0
done:	.dword	0
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
