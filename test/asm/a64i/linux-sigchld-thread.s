# a64i's program (crt-sigchld-1225): SIGCHLD is the process's, not the thread's that looks. SIGCHLD blocked; a thread waits for it in
# rt_sigtimedwait({SIGCHLD}, info, {1, 0}); the main thread starts a child that execve's the program itself again and ends
# after 20 ms (3), and reaps it by wait4: the thread takes SIGCHLD (17, CLD_EXITED, si_status 3, si_pid the child's). Eight rounds of it, as
# a64i made it pending in the thread that looked first, the main one in most, and the thread's wait timed out (EAGAIN): 2 to 6 of the 8
# were right, and one round alone passed now and then (crt-sigchld-2-1225).
# with: lib/out.s
# lockstep: first-thread
# exit: 0
# stdout: "0000000000000008\n"
# stdout: "0000000000000008\n"
# stdout: "done.\n"
	.text
	.globl	_start
_start:
	ldr	x0, [sp]
	ldr	x19, [sp, #8]
	cmp	x0, #2
	b.eq	quick
	sub	sp, sp, #256
	mov	x21, sp
	adrp	x9, av2
	add	x9, x9, :lo12:av2
	str	x19, [x9]
	// rt_sigprocmask(SIG_BLOCK, {SIGCHLD}, 0, 8)
	mov	x0, #0
	adrp	x1, set
	add	x1, x1, :lo12:set
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	// the thread: clone(CLONE_VM|CLONE_FS|CLONE_FILES|CLONE_SIGHAND|CLONE_THREAD|CLONE_SYSVSEM, its stack)
	mov	x0, #0x0f00
	movk	x0, #0x0005, lsl #16
	adrp	x1, stack_top
	add	x1, x1, :lo12:stack_top
	mov	x2, #0
	mov	x3, #0
	mov	x4, #0
	mov	x8, #220
	svc	#0
	cbz	x0, thread
	mov	x20, #0 // the rounds wait4 was right in, and the thread's wait
	mov	x22, #0
	mov	x24, #8
	// until the thread waits; then 20 ms more
1:	adrp	x9, state
	ldr	x0, [x9, :lo12:state]
	cmp	x0, #1
	b.eq	2f
	mov	x8, #124
	svc	#0
	b	1b
2:	movz	x1, #0x2d00
	movk	x1, #0x131, lsl #16
	bl	nap
	// a child that ends at once (3); wait4(pid, x21, 0, 0)
	mov	x0, #0x4111
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x4, #0
	mov	x8, #220
	svc	#0
	cbz	x0, child
	mov	x23, x0
	add	x1, x21, #0
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	cmp	x0, x23
	ldr	w0, [x21]
	mov	w1, #0x300
	ccmp	w0, w1, #0, eq
	cinc	x20, x20, eq
	// until the thread's wait ended
3:	adrp	x9, state
	ldr	x0, [x9, :lo12:state]
	cmp	x0, #2
	b.eq	4f
	movz	x1, #0x9680
	movk	x1, #0x98, lsl #16
	bl	nap
	b	3b
4:	adrp	x9, res
	add	x9, x9, :lo12:res
	ldr	x0, [x9]
	cmp	x0, #17
	ldr	w0, [x9, #16]
	ccmp	w0, #1, #0, eq
	ldr	w0, [x9, #32]
	ccmp	w0, #3, #0, eq
	ldr	w0, [x9, #24]
	ccmp	w0, w23, #0, eq
	cinc	x22, x22, eq
	// the next round: the thread waits again
	adrp	x9, state
	str	xzr, [x9, :lo12:state]
	subs	x24, x24, #1
	b.ne	1b
	mov	x0, x20
	bl	put_hex
	mov	x0, x22
	bl	put_hex
	add	sp, sp, #256
	adr	x0, msg
	mov	x1, #6
	bl	put_str
	b	exit0
	// the thread: rt_sigtimedwait({SIGCHLD}, res+8, {1, 0}, 8), its answer at res, then state 2, and again once it is 0
thread:	adrp	x9, state
	add	x9, x9, :lo12:state
	mov	x0, #1
	str	x0, [x9]
	adrp	x0, set
	add	x0, x0, :lo12:set
	adrp	x1, res
	add	x1, x1, :lo12:res
	add	x1, x1, #8
	adrp	x2, t1
	add	x2, x2, :lo12:t1
	mov	x3, #8
	mov	x8, #137
	svc	#0
	adrp	x9, res
	str	x0, [x9, :lo12:res]
	adrp	x9, state
	add	x9, x9, :lo12:state
	mov	x0, #2
	str	x0, [x9]
5:	mov	x8, #124
	svc	#0
	ldr	x0, [x9]
	cbnz	x0, 5b
	b	thread
child:	mov	x0, x19
	adrp	x1, av2
	add	x1, x1, :lo12:av2
	adrp	x2, ev
	add	x2, x2, :lo12:ev
	mov	x8, #221
	svc	#0
	mov	x0, #99
	mov	x8, #93
	svc	#0
quick:	sub	sp, sp, #16
	str	xzr, [sp]
	movz	x1, #0x2d00
	movk	x1, #0x131, lsl #16
	str	x1, [sp, #8]
	mov	x0, sp
	mov	x1, sp
	mov	x8, #101
	svc	#0
	mov	x0, #3
	mov	x8, #93
	svc	#0
	// nap: a sleep of x1 ns (below a second)
nap:	str	xzr, [x21, #144]
	str	x1, [x21, #152]
	add	x0, x21, #144
	add	x1, x21, #144
	mov	x8, #101
	svc	#0
	ret
msg:	.ascii	"done.\n"
	.balign	4
	.data
	.balign	16
state:	.quad	0
set:	.quad	0x10000
t1:	.quad	1, 0
av2:	.quad	0, arg, 0
ev:	.quad	0
res:	.space	136
arg:	.asciz	"s"
	.balign	16
stack:	.space	16384
stack_top:
