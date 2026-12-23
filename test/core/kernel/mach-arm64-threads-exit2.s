# CRS23 row 36 (doc/core/SPEC.md §44.11), the review's F4: two clone sites, so mach$thread must go on at each one's own place: the main thread ends by
# exit 3 at once, the first thread ends by exit 5 at once, the second yields 50 times, writes, exit 6. This processor: "c\n" and 6, the status
# of the last thread to end (a9a3's [:ends 6]), as the evaluator.
# exit: 6
# stdout: "c\n"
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
	cbz	x0, quick
	mov	x0, #0x0f00
	movk	x0, #0x3d, lsl #16
	adrp	x1, stktop2
	add	x1, x1, :lo12:stktop2
	adrp	x2, ptid
	add	x2, x2, :lo12:ptid
	mov	x3, #0
	adrp	x4, word
	add	x4, x4, :lo12:word
	mov	x8, #220
	svc	#0
	cbz	x0, slow
	mov	x0, #3
	mov	x8, #93
	svc	#0
quick:	mov	x0, #5
	mov	x8, #93
	svc	#0
slow:	mov	x19, #50
1:	mov	x8, #124
	svc	#0
	subs	x19, x19, #1
	b.ne	1b
	mov	x0, #1
	adrp	x1, cmsg
	add	x1, x1, :lo12:cmsg
	mov	x2, #2
	mov	x8, #64
	svc	#0
	mov	x0, #6
	mov	x8, #93
	svc	#0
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
