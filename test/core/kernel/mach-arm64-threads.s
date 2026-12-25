# CRS23 row 36 (doc/core/SPEC.md §44.11): a thread made as musl's pthread_create makes it, clone in arm64's order with
# CLONE_VM|CLONE_FS|CLONE_FILES|CLONE_SIGHAND|CLONE_THREAD|CLONE_SYSVSEM|CLONE_SETTLS|CLONE_PARENT_SETTID|CLONE_CHILD_CLEARTID: the child on
# its stack with TPIDR_EL0 its block, which waits for the parent by a loop that makes no system call; both count to 30000 through a call,
# each adding one to a shared word by LDAXR/STLXR as often; the parent waits on ctid by futex for the child's exit. The exit status 0, or the
# failing step's
# exit: 0
# stdout: "ok\n"
	.text
	.globl	_start
_start:	mov	x19, #1			// 1: clone; the parent gets the child's id, also at ptid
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
	mov	x20, x0
	mov	x19, #2			// 2: sched_yield lets the child run, which waits for ping by a loop of no system call; then ping
	mov	x8, #124
	svc	#0
	adrp	x9, ping
	add	x9, x9, :lo12:ping
	mov	x10, #1
	str	x10, [x9]
	mov	x19, #3			// 3: the parent's count
	bl	work
	mov	x9, #30000
	cmp	x21, x9
	b.ne	fail
	mov	x19, #4			// 4: futex(ctid, FUTEX_WAIT, value) until the child's exit clears ctid and wakes it
wait:	adrp	x0, ctid
	add	x0, x0, :lo12:ctid
	ldr	w2, [x0]
	cbz	w2, 3f
	mov	x1, #0
	mov	x3, #0
	mov	x8, #98
	svc	#0
	b	wait
3:	mov	x19, #5			// 5: the child's TPIDR_EL0 and sp; 6: its count; 7: the shared word; 8: its id at ptid; 9: ping seen
	adrp	x9, seen
	ldr	x10, [x9, :lo12:seen]
	cmp	x10, #1
	b.ne	fail
	mov	x19, #6
	adrp	x9, ccount
	ldr	x10, [x9, :lo12:ccount]
	mov	x11, #30000
	cmp	x10, x11
	b.ne	fail
	mov	x19, #7
	adrp	x9, shared
	ldr	x10, [x9, :lo12:shared]
	mov	x11, #60000
	cmp	x10, x11
	b.ne	fail
	mov	x19, #8
	adrp	x9, ptid
	ldr	w10, [x9, :lo12:ptid]
	cmp	w10, w20
	b.ne	fail
	mov	x19, #9
	adrp	x9, pinged
	ldr	x10, [x9, :lo12:pinged]
	cmp	x10, #1
	b.ne	fail
	mov	x0, #1
	adrp	x1, okmsg
	add	x1, x1, :lo12:okmsg
	mov	x2, #3
	mov	x8, #64
	svc	#0
	mov	x0, #0
	mov	x8, #94
	svc	#0
fail:	mov	x0, x19
	mov	x8, #94
	svc	#0

	// the child: TPIDR_EL0 its block and sp its stack seen; ping awaited by a loop of no system call and no bound (a bound is a wall-clock guess
	// on a processor: at load 21 on 8 cores, 10000000 turns ran out in 15 runs of 200 here; and a cost on the evaluator: 100000000 turns took about
	// 50 s of its 60 under :no-yield). The evaluator lets the parent run within one budget (10000 backward branches); under :no-yield, ci's
	// own count of them off, nothing does, and the run ends by ci's named fault, 142, whatever the load. Then its count,
	// then its exit alone
child:	mov	x12, #9
	mrs	x10, tpidr_el0
	adrp	x11, tlsblk
	add	x11, x11, :lo12:tlsblk
	cmp	x10, x11
	b.ne	4f
	mov	x10, sp
	adrp	x11, stktop
	add	x11, x11, :lo12:stktop
	cmp	x10, x11
	b.ne	4f
	mov	x12, #1
4:	adrp	x9, seen
	str	x12, [x9, :lo12:seen]
	adrp	x9, ping
	add	x9, x9, :lo12:ping
1:	ldr	x11, [x9]
	cbz	x11, 1b
	mov	x12, #1
3:	adrp	x9, pinged
	str	x12, [x9, :lo12:pinged]
	bl	work
	adrp	x9, ccount
	str	x21, [x9, :lo12:ccount]
	mov	x0, #0
	mov	x8, #93
	svc	#0

// work: x21 counted to 30000 through a call of bump, and the shared word one more each time by an LDAXR/STLXR loop
work:	stp	x29, x30, [sp, #-16]!
	mov	x21, #0
	mov	x22, #30000
	adrp	x23, shared
	add	x23, x23, :lo12:shared
5:	mov	x0, x21
	bl	bump
	mov	x21, x0
6:	ldaxr	x9, [x23]
	add	x9, x9, #1
	stlxr	w10, x9, [x23]
	cbnz	w10, 6b
	subs	x22, x22, #1
	b.ne	5b
	ldp	x29, x30, [sp], #16
	ret
bump:	add	x0, x0, #1
	ret

	.data
	.p2align	3
ptid:	.dword	0
ctid:	.dword	0
seen:	.dword	0
ping:	.dword	0
pinged:	.dword	0
ccount:	.dword	0
shared:	.dword	0
tlsblk:	.dword	0, 0
okmsg:	.ascii	"ok\n"
	.bss
	.p2align	4
stk:	.zero	16384
stktop:
