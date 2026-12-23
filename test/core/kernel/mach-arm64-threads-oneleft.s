# CRS23 row 36 (doc/core/SPEC.md §44.11), the review's F3: the child ends at once; the parent, alone now, waits by futex (looping, as every caller does) on a word no one wakes.
# Linux: it never ends. The evaluator should end it by name.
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
	adrp	x0, word
	add	x0, x0, :lo12:word
3:	mov	x1, #128
	mov	x2, #0
	mov	x3, #0
	mov	x8, #98
	svc	#0
	b	3b
child:	mov	x0, #0
	mov	x8, #93
	svc	#0
	.data
	.p2align	3
ptid:	.dword	0
ctid:	.dword	0
ctid2:	.dword	0
ctid3:	.dword	0
word:	.dword	0
word2:	.dword	0
shared:	.dword	0
ts:	.dword	0, 10000000
tlsblk:	.dword	0, 0
okmsg:	.ascii	"ok\n"
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
	.zero	16
stk2:	.zero	16384
stktop2:
	.zero	16
stk3:	.zero	16384
stktop3:
