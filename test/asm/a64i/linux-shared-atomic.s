# a64i's program (emu-shared-atomics-1225): atomic instructions of two processes on one MAP_SHARED mapping of a file are atomic between them, as on the
# CPU: emu's AS.Swap, the host's compare-and-swap (a load and a store before, which lost a third of the additions without a word). The program
# starts itself again twice (clone CLONE_VM|CLONE_VFORK, execve) with a letter; each child maps the file, says at its letter's byte that it is there,
# waits for the other's (some 10 s at most: 42) and adds 1 100,000 times by ldadd (4), ldxr and stxr (5), cas (6), ldaddb (7, modulo 256), ldxp and stxp
# of two words (8, 9) and casp of two words (10, 11).
# The parent waits for both and holds each count to 200,000. The exit status 0, or the number of the step that
# failed (a child's own from 40). Its control: EMU_INJECT=torn, the load and the store again.
# lockstep: none (a64i's lockstep has a copy of a shared file's bytes and follows no child)
# exit: 0
	.arch_extension lse
	.text
	.globl	_start
_start:
	ldr	x0, [sp]
	ldr	x24, [sp, #8]
	add	x25, sp, #16
	add	x25, x25, x0, lsl #3
	cmp	x0, #2
	b.eq	again
	// 1: the file, 4096 zeros, mapped
	mov	x19, #1
	mov	x2, #0x242
	bl	open
	mov	x20, x0
	mov	x1, #4096
	mov	x8, #46
	svc	#0
	cbnz	x0, fail
	bl	map
	mov	x21, x0
	// 2, 3: the two children, each ended with 0
	mov	x19, #2
	mov	w1, #97
	bl	child
	mov	w1, #98
	bl	child
	mov	x19, #3
	bl	reap
	bl	reap
	// 4-11: the counts
	movz	x9, #0x0d40
	movk	x9, #3, lsl #16
	mov	x19, #4
	ldr	x10, [x21]
	cmp	x10, x9
	b.ne	fail
	mov	x19, #5
	ldr	x10, [x21, #8]
	cmp	x10, x9
	b.ne	fail
	mov	x19, #6
	ldr	x10, [x21, #16]
	cmp	x10, x9
	b.ne	fail
	mov	x19, #7
	ldrb	w10, [x21, #27]
	cmp	w10, #64
	b.ne	fail
	mov	x19, #8
	ldr	w10, [x21, #32]
	cmp	x10, x9
	b.ne	fail
	mov	x19, #9
	ldr	w10, [x21, #36]
	cmp	x10, x9
	b.ne	fail
	mov	x19, #10
	ldr	w10, [x21, #40]
	cmp	x10, x9
	b.ne	fail
	mov	x19, #11
	ldr	w10, [x21, #44]
	cmp	x10, x9
	b.ne	fail
	// 12: the file removed
	mov	x19, #12
	mov	x0, #-100
	adrp	x1, name
	add	x1, x1, :lo12:name
	mov	x2, #0
	mov	x8, #35
	svc	#0
	cbnz	x0, fail
	mov	x19, #0
fail:	mov	x0, x19
out:	mov	x8, #94
	svc	#0

// child: this program run with the letter w1
child:	adrp	x9, letter
	strb	w1, [x9, :lo12:letter]
	mov	x0, #0x4111
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x4, #0
	mov	x8, #220
	svc	#0
	cbz	x0, exec
	tbnz	x0, #63, fail
	ret

exec:	mov	x0, x24
	adrp	x1, args
	add	x1, x1, :lo12:args
	str	x24, [x1]
	adrp	x9, letter
	add	x9, x9, :lo12:letter
	str	x9, [x1, #8]
	mov	x2, x25
	mov	x8, #221
	svc	#0
	mov	x0, #40
	b	out

// reap: a child waited for, its status 0
reap:	mov	x0, #-1
	adrp	x1, status
	add	x1, x1, :lo12:status
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	tbnz	x0, #63, fail
	ldr	w9, [x1]
	cbnz	w9, fail
	ret

again:	ldr	x9, [sp, #16]
	ldrb	w22, [x9]
	mov	x19, #41
	mov	x2, #2
	bl	open
	mov	x20, x0
	bl	map
	mov	x21, x0
	add	x9, x21, #64
	mov	w10, #1
	strb	w10, [x9, x22]
	mov	w11, #195			// the other letter, 97 + 98 - this one
	sub	w11, w11, w22
	mov	x19, #42
	mov	x12, #0x8000000
1:	subs	x12, x12, #1
	b.eq	fail
	ldrb	w10, [x9, x11]
	cbz	w10, 1b
	movz	x23, #0x86a0
	movk	x23, #1, lsl #16
	add	x12, x21, #8
	add	x13, x21, #16
	add	x14, x21, #27
	add	x15, x21, #32
	add	x16, x21, #40
	mov	x1, #1
2:	ldadd	x1, x2, [x21]
3:	ldxr	x2, [x12]
	add	x2, x2, #1
	stxr	w3, x2, [x12]
	cbnz	w3, 3b
	ldr	x2, [x13]
4:	mov	x4, x2
	add	x3, x2, #1
	cas	x2, x3, [x13]
	cmp	x2, x4
	b.ne	4b
	ldaddb	w1, w2, [x14]
5:	ldxp	w2, w3, [x15]
	add	w2, w2, #1
	add	w3, w3, #1
	stxp	w4, w2, w3, [x15]
	cbnz	w4, 5b
	ldp	w4, w5, [x16]
6:	mov	w8, w4
	mov	w9, w5
	add	w6, w4, #1
	add	w7, w5, #1
	casp	w4, w5, w6, w7, [x16]
	cmp	w4, w8
	ccmp	w5, w9, #0, eq
	b.ne	6b
	subs	x23, x23, #1
	b.ne	2b
	mov	x0, #0
	b	out

// open: openat(AT_FDCWD, name, x2, 0600)
open:	mov	x0, #-100
	adrp	x1, name
	add	x1, x1, :lo12:name
	mov	x3, #0x180
	mov	x8, #56
	svc	#0
	tbnz	x0, #63, fail
	ret

// map: the file's 4096 bytes, readable and writable, shared
map:	mov	x0, #0
	mov	x1, #4096
	mov	x2, #3
	mov	x3, #1
	mov	x4, x20
	mov	x5, #0
	mov	x8, #222
	svc	#0
	tbnz	x0, #63, fail
	ret

	.data
name:	.asciz	"linux-shared-atomic.tmp"
letter:	.asciz	"a"
	.balign	8
args:	.quad	0, 0, 0
status:	.quad	0
