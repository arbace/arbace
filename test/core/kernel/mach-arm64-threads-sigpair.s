# mach-thread-controls-1226's review (doc/core/SPEC.md §44.11): two threads add 1 to a word 40000 times each by LDAXR and STLXR, in a program that installs a
# signal's handler (§44.10; no signal comes). In such a program each load and store asks mach$holes, a call, and ci may let the other thread run at a call:
# between the store-conditional's look at its reservation and its store. The reservation is asked again after the call; without that (:held-once) an old
# value goes over all that the other thread has added meanwhile. One more store in every other turn moves the calls against ci's 20000. The exit status: 1 when the
# sum is not 80000
# exit: 0
	.text
	.globl	_start
_start:	adrp	x1, act
	add	x1, x1, :lo12:act
	adr	x9, handler
	str	x9, [x1]
	movz	x9, #0x400, lsl #16
	str	x9, [x1, #8]
	adr	x9, restorer
	str	x9, [x1, #16]
	mov	x0, #10
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	mov	x0, #0x0f00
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
	adrp	x25, done
	add	x25, x25, :lo12:done
	mov	x20, #0
	mov	x21, #40000
	cbz	x0, child
1:	ldaxr	x9, [x23]
	add	x9, x9, #1
	stlxr	w11, x9, [x23]
	cbnz	w11, 1b
	tbz	x21, #0, 3f
	str	x9, [sp, #-16]
3:	subs	x21, x21, #1
	b.ne	1b
2:	mov	x8, #124
	svc	#0
	ldar	x9, [x25]
	cbz	x9, 2b
	ldr	x9, [x23]
	mov	x10, #40000
	add	x10, x10, x10
	cmp	x9, x10
	cset	x0, ne
	mov	x8, #94
	svc	#0
child:	ldaxr	x9, [x23]
	add	x9, x9, #1
	stlxr	w11, x9, [x23]
	cbnz	w11, child
	tbz	x21, #0, 4f
	str	x9, [sp, #-16]
4:	subs	x21, x21, #1
	b.ne	child
	mov	x9, #1
	stlr	x9, [x25]
	mov	x0, #0
	mov	x8, #93
	svc	#0
handler:	ret
restorer:	mov	x8, #139
	svc	#0
	.bss
	.p2align	4
act:	.zero	64
shared:	.zero	8
done:	.zero	8
stk:	.zero	16384
stktop:
