# CRS23 row 36 (doc/core/SPEC.md §44.11), the review's F1: two threads each add 1 to a shared word 30000 times by LDAXR/STLXR with a call
# between the pair (the callee makes 8 calls more, straight-line); the parent waits for the child's exit by futex on ctid. Linux: another
# thread that ran between the pair clears the monitor, so STLXR fails and the word is 60000 (exit 0, "ok"); a lost update ends with 7.
# exit: 0
# stdout: "ok\n"
	.text
	.globl	_start
_start:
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
	bl	work
wait:	adrp	x0, ctid
	add	x0, x0, :lo12:ctid
	ldr	w2, [x0]
	cbz	w2, 3f
	mov	x1, #0
	mov	x3, #0
	mov	x8, #98
	svc	#0
	b	wait
3:	adrp	x9, shared
	ldr	x10, [x9, :lo12:shared]
	mov	x11, #60000
	cmp	x10, x11
	b.ne	bad
	mov	x0, #1
	adrp	x1, okmsg
	add	x1, x1, :lo12:okmsg
	mov	x2, #3
	mov	x8, #64
	svc	#0
	mov	x0, #0
	mov	x8, #94
	svc	#0
bad:	mov	x0, #7
	mov	x8, #94
	svc	#0
child:	bl	work
	mov	x0, #0
	mov	x8, #93
	svc	#0
work:	stp	x29, x30, [sp, #-16]!
	mov	x22, #30000
	adrp	x23, shared
	add	x23, x23, :lo12:shared
5:	ldaxr	x9, [x23]
	bl	inc
	stlxr	w10, x9, [x23]
	cbnz	w10, 5b
	subs	x22, x22, #1
	b.ne	5b
	ldp	x29, x30, [sp], #16
	ret
inc:	mov	x24, x30
	bl	nop
	bl	nop
	bl	nop
	bl	nop
	bl	nop
	bl	nop
	bl	nop
	bl	nop
	add	x9, x9, #1
	mov	x30, x24
	ret
nop:	ret
	.data
	.p2align	3
ptid:	.dword	0
ctid:	.dword	0
word:	.dword	0
shared:	.dword	0
tlsblk:	.dword	0, 0
okmsg:	.ascii	"ok\n"
cmsg:	.ascii	"c\n"
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
	.zero	16
stk2:	.zero	16384
stktop2:
