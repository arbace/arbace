# mach-thread-controls-1226's review (doc/core/SPEC.md §44.11): mach-arm64-threads-loop with a child that never makes a call, a system call or a pair of its
# own while the pairs last: it waits by a loop of no call and stores to the reserved word by a plain store, 32 times between the parent's LDAXR and STLXR, so
# each STLXR must fail. The parent finds that the child has run only by what the child's own loop has marked. In the text the child's yield, every
# 10000 backward branches, marks too, before ci's count hands over twice in a row, and hides a loop without its mark; without that yield (:no-yield) and on the
# native road, where what leaves the image counts besides, it does not. The exit status: 1 when an STLXR passed, 8 besides when the last store is not
# the child's. Nothing is bounded, and no order of the threads changes the answer.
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
	b.ne	child
	str	x20, [x23]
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
