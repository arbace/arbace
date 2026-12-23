# crs23-clone-1223 (doc/core/SPEC.md §44.11): rt_sigprocmask in a program that makes a thread and installs no handler, as musl's
# pthread_create calls it (the application's signals blocked around clone, then the old mask again): passed on in such a program too
# (run.ae's `threads`). The parent blocks SIGUSR1 and SIGUSR2, the old mask 0 (2); clones a thread (3), which reads its mask, the parent's
# as it was at clone, and exits alone; the parent sets its old mask again and reads it, 0 (4), waits on ctid for the child's exit (5) and
# checks the child's mask (6). The exit status 0, or the failing step's
# exit: 0
	.text
	.globl	_start
_start:	mov	x19, #2
	mov	x0, #0
	adrp	x1, blockset
	add	x1, x1, :lo12:blockset
	adrp	x2, oldset
	add	x2, x2, :lo12:oldset
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cbnz	x0, fail
	adrp	x9, oldset
	ldr	x10, [x9, :lo12:oldset]
	cbnz	x10, fail
	mov	x19, #3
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
	tbnz	x0, #63, fail
	mov	x19, #4
	mov	x0, #2
	adrp	x1, oldset
	add	x1, x1, :lo12:oldset
	adrp	x2, nowset
	add	x2, x2, :lo12:nowset
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cbnz	x0, fail
	mov	x0, #0
	mov	x1, #0
	adrp	x2, nowset
	add	x2, x2, :lo12:nowset
	mov	x3, #8
	mov	x8, #135
	svc	#0
	cbnz	x0, fail
	adrp	x9, nowset
	ldr	x10, [x9, :lo12:nowset]
	cbnz	x10, fail
	mov	x19, #5			// futex(ctid, FUTEX_WAIT, value) until the child's exit clears ctid and wakes it
wait:	adrp	x0, ctid
	add	x0, x0, :lo12:ctid
	ldr	w2, [x0]
	cbz	w2, 3f
	mov	x1, #0
	mov	x3, #0
	mov	x8, #98
	svc	#0
	b	wait
3:	mov	x19, #6
	adrp	x9, childset
	ldr	x10, [x9, :lo12:childset]
	adrp	x9, blockset
	ldr	x11, [x9, :lo12:blockset]
	cmp	x10, x11
	b.ne	fail
	mov	x0, #0
	mov	x8, #94
	svc	#0
fail:	mov	x0, x19
	mov	x8, #94
	svc	#0

	// the child: its mask read (SIG_BLOCK of nothing), then its exit alone
child:	mov	x0, #0
	mov	x1, #0
	adrp	x2, childset
	add	x2, x2, :lo12:childset
	mov	x3, #8
	mov	x8, #135
	svc	#0
	mov	x0, #0
	mov	x8, #93
	svc	#0

	.data
	.p2align	3
blockset: .dword 0xc00
oldset:	.dword	0x5a
nowset:	.dword	0x5a
childset: .dword 0x5a
ptid:	.dword	0
ctid:	.dword	0
tlsblk:	.dword	0, 0
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
