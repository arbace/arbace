# CRS23 row 36 (doc/core/SPEC.md §44.11), the review's F2: clone with CLONE_VM|CLONE_THREAD alone, no CLONE_SIGHAND. Linux: -EINVAL
# (copy_process: CLONE_THREAD needs CLONE_SIGHAND), "ok" and 0; a thread made instead ends with 8 (the parent) or 9 (the child).
# exit: 0
# stdout: "ok\n"
	.text
	.globl	_start
_start:	mov	x0, #0x100
	movk	x0, #0x1, lsl #16
	adrp	x1, stktop
	add	x1, x1, :lo12:stktop
	mov	x2, #0
	mov	x3, #0
	mov	x4, #0
	mov	x8, #220
	svc	#0
	cbz	x0, child
	cmn	x0, #22
	b.ne	made
	mov	x0, #1
	adrp	x1, okmsg
	add	x1, x1, :lo12:okmsg
	mov	x2, #3
	mov	x8, #64
	svc	#0
	mov	x0, #0
	mov	x8, #94
	svc	#0
made:	mov	x0, #8
	mov	x8, #94
	svc	#0
child:	mov	x0, #9
	mov	x8, #94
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
