# CRS23 row 36 (doc/core/SPEC.md §44.11): another thread stores to the reserved word between LDAXR and STLXR, in every one of 34 pairs, so each
# STLXR must fail, on a processor (the store clears the monitor) as on the evaluator. The parent reserves the word, tells the child (go), and
# waits for its store (done) between the pair, in one of three ways, each a way threads change hands on the evaluator:
#   1: calls alone, 32767 of them in straight recursion: ci's own switch at a call (every 20000 calls); no backward branch, no system call
#   2: a pause-like hint: the lowered text's yield
#   4: a function of one loop of no call, 32 times, 8191 calls before each pair: ci's switch at a backward branch (every 20000 calls and backward branches together) or the lowered
#      text's yield (every 10000 backward branches), whichever comes first; the calls before move the one against the other, so that each comes first in some
# The exit status is the sum of the ways in which an STLXR passed, 8 besides when the child's stores are not all there. The child waits by
# sched_yield, stores, and is done; nothing is bounded, and no order of the threads or their speed changes the answer.
# exit: 0
	.text
	.globl	_start
_start:	mov	x9, #2			// a backward branch: the first one or store-conditional of a program spends the text's budget, 0 until then, and
0:	subs	x9, x9, #1		// yields, which would drop the first pair's reservation whatever way 1 does
	b.ne	0b
	mov	x0, #0x0f00		// CLONE_VM|FS|FILES|SIGHAND|THREAD|SYSVSEM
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
	mov	x19, #0			// the ways that failed

	ldaxr	x9, [x23]		// 1: calls
	add	x9, x9, #1
	str	x20, [x24]
1:	mov	x0, #14
	bl	tree
	ldar	x10, [x25]
	cmp	x10, x20
	b.ne	1b
	stlxr	w11, x9, [x23]
	cbnz	w11, 2f
	orr	x19, x19, #1
2:	add	x20, x20, #1

	ldaxr	x9, [x23]		// 2: the hint
	add	x9, x9, #1
	str	x20, [x24]
1:	yield
	ldar	x10, [x25]
	cmp	x10, x20
	b.ne	1b
	stlxr	w11, x9, [x23]
	cbnz	w11, 2f
	orr	x19, x19, #2
2:	add	x20, x20, #1

3:	mov	x0, #12			// 4: a loop of no call, in a function
	bl	tree
	ldaxr	x9, [x23]
	add	x9, x9, #1
	str	x20, [x24]
	bl	spin
	stlxr	w11, x9, [x23]
	cbnz	w11, 2f
	orr	x19, x19, #4
2:	add	x20, x20, #1
	cmp	x20, #35
	b.ne	3b

	ldr	x9, [x23]
	cmp	x9, #34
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
	cmp	x20, #35
	b.ne	child
	mov	x0, #0
	mov	x8, #93
	svc	#0

// spin: until the child's store is there
spin:	ldar	x10, [x25]
	cmp	x10, x20
	b.ne	spin
	ret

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
