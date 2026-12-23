# crs23-clone-1223 (doc/core/SPEC.md §44.11): clone of a thread by a number that memory holds, as syscall() calls it. The lowering does not
# know the number at the svc, takes the call for no clone (a :clones hook, as :signals does), and lowers the program with no thread; the
# clone traps there by name: "a clone whose number was not known where it was lowered". This processor makes the thread, which exits alone;
# the parent waits on ctid for its exit and ends with 0
# exit: 0
	.text
	.globl	_start
_start:	mov	x0, #0x0f00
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
	adrp	x9, number
	ldr	x8, [x9, :lo12:number]
	svc	#0
	cbz	x0, child
	tbnz	x0, #63, fail
wait:	adrp	x0, ctid
	add	x0, x0, :lo12:ctid
	ldr	w2, [x0]
	cbz	w2, 3f
	mov	x1, #0
	mov	x3, #0
	mov	x8, #98
	svc	#0
	b	wait
3:	mov	x0, #0
	mov	x8, #94
	svc	#0
fail:	mov	x0, #1
	mov	x8, #94
	svc	#0
child:	mov	x0, #0
	mov	x8, #93
	svc	#0

	.data
	.p2align	3
number:	.dword	220
ptid:	.dword	0
ctid:	.dword	0
tlsblk:	.dword	0, 0
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
