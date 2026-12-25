# a64i's program (crt-sigchld-1225): SIGCHLD of children that execve, the program itself again with one, two or three arguments (an end
# at once with 3, after 50 ms or after 100 ms with 1). A handler with SA_RESTART counts the signals: 60 children each reaped by wait4 of
# its pid, 60 waited and 60 signals (a64i lost those of the children wait4 reaped before its watch saw the end, 8 to 15 of 60). Without
# SA_RESTART a child's end ends nanosleep, ppoll and a timed futex wait of 5 s (EINTR; a64i waited the whole time), and with it a read of
# a pipe its handler writes to returns the byte (a64i's read never returned). SA_NOCLDWAIT and two children: wait4(-1) EINTR; SIG_IGN and
# one child: wait4(-1) ECHILD (a64i's returned the child's pid both times).
# with: lib/out.s
# lockstep: first-thread
# exit: 0
# stdout: "000000000000003c\n"
# stdout: "000000000000003c\n"
# stdout: "fffffffffffffffc\n"
# stdout: "fffffffffffffffc\n"
# stdout: "fffffffffffffffc\n"
# stdout: "0000000000000001\n"
# stdout: "fffffffffffffffc\n"
# stdout: "fffffffffffffff6\n"
# stdout: "done.\n"
	.text
	.globl	_start
_start:
	ldr	x0, [sp]
	ldr	x19, [sp, #8]
	cmp	x0, #2
	b.eq	quick
	b.gt	slow
	sub	sp, sp, #256
	mov	x21, sp
	adrp	x9, av2
	add	x9, x9, :lo12:av2
	str	x19, [x9]
	adrp	x9, av3
	add	x9, x9, :lo12:av3
	str	x19, [x9]
	adrp	x9, av4
	add	x9, x9, :lo12:av4
	str	x19, [x9]
	// the handler with SA_RESTART; 60 children that end at once, each waited by wait4(pid, x21, 0, 0): 60 waited, 60 signals
	adrp	x1, act1
	add	x1, x1, :lo12:act1
	bl	setact
	mov	x20, #0
	mov	x24, #60
1:	adrp	x22, av2
	add	x22, x22, :lo12:av2
	bl	spawn
	mov	x23, x0
	add	x1, x21, #0
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	cmp	x0, x23
	cinc	x20, x20, eq
	subs	x24, x24, #1
	b.ne	1b
	mov	x0, x20
	bl	put_hex
	movz	x1, #0xe100
	movk	x1, #0x5f5, lsl #16
	bl	nap
	adrp	x9, cnt
	ldr	x0, [x9, :lo12:cnt]
	bl	put_hex
	// the handler without SA_RESTART; a child that ends after 50 ms, then nanosleep({5, 0}): EINTR
	adrp	x1, act2
	add	x1, x1, :lo12:act2
	bl	setact
	bl	spawn50
	bl	put5
	add	x0, x21, #128
	add	x1, x21, #128
	mov	x8, #101
	svc	#0
	bl	put_hex
	bl	reap
	// ppoll(0, 0, {5, 0}, 0, 8): EINTR
	bl	spawn50
	bl	put5
	mov	x0, #0
	mov	x1, #0
	add	x2, x21, #128
	mov	x3, #0
	mov	x4, #8
	mov	x8, #73
	svc	#0
	bl	put_hex
	bl	reap
	// futex(&word, FUTEX_WAIT_PRIVATE, 0, {5, 0}): EINTR
	bl	spawn50
	bl	put5
	adrp	x0, word
	add	x0, x0, :lo12:word
	mov	x1, #128
	mov	x2, #0
	add	x3, x21, #128
	mov	x8, #98
	svc	#0
	bl	put_hex
	bl	reap
	// the handler with SA_RESTART writes a byte to a pipe: a read of it returns the byte (1)
	add	x0, x21, #192
	mov	x1, #0
	mov	x8, #59
	svc	#0
	ldr	w0, [x21, #196]
	adrp	x9, pfd
	str	x0, [x9, :lo12:pfd]
	adrp	x1, act1
	add	x1, x1, :lo12:act1
	bl	setact
	bl	spawn50
	ldr	w0, [x21, #192]
	add	x1, x21, #200
	mov	x2, #8
	mov	x8, #63
	svc	#0
	bl	put_hex
	adrp	x9, pfd
	str	xzr, [x9, :lo12:pfd]
	bl	reap
	// SA_NOCLDWAIT with the handler without SA_RESTART; children of 50 and 100 ms; wait4(-1, x21, 0, 0): EINTR; then 200 ms
	adrp	x1, act3
	add	x1, x1, :lo12:act3
	bl	setact
	bl	spawn50
	adrp	x22, av4
	add	x22, x22, :lo12:av4
	bl	spawn
	movn	x0, #0
	add	x1, x21, #0
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	bl	put_hex
	movz	x1, #0xc200
	movk	x1, #0xbeb, lsl #16
	bl	nap
	// SIG_IGN; a child of 50 ms; wait4(-1, x21, 0, 0): ECHILD
	adrp	x1, ign
	add	x1, x1, :lo12:ign
	bl	setact
	bl	spawn50
	movn	x0, #0
	add	x1, x21, #0
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	bl	put_hex
	add	sp, sp, #256
	adr	x0, msg
	mov	x1, #6
	bl	put_str
	b	exit0
	// the image again: 3 at once (one argument), 1 after 50 ms (two) or 100 ms (three)
quick:	mov	x0, #3
	mov	x8, #93
	svc	#0
slow:	sub	sp, sp, #16
	str	xzr, [sp]
	movz	x1, #0xf080
	movk	x1, #0x2fa, lsl #16
	cmp	x0, #3
	b.eq	2f
	movz	x1, #0xe100
	movk	x1, #0x5f5, lsl #16
2:	str	x1, [sp, #8]
	mov	x0, sp
	mov	x1, sp
	mov	x8, #101
	svc	#0
	mov	x0, #1
	mov	x8, #93
	svc	#0
	// setact: rt_sigaction(SIGCHLD, x1, 0, 8)
setact:	mov	x0, #17
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	ret
	// put5: {5, 0} at x21+128
put5:	mov	x0, #5
	str	x0, [x21, #128]
	str	xzr, [x21, #136]
	ret
	// nap: a sleep of x1 ns (below a second), made again when a handler cuts it
nap:	str	xzr, [x21, #144]
	str	x1, [x21, #152]
3:	add	x0, x21, #144
	add	x1, x21, #144
	mov	x8, #101
	svc	#0
	cmn	x0, #4
	b.eq	3b
	ret
	// reap: wait4(-1, 0, 0, 0)
reap:	movn	x0, #0
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	ret
	// spawn50: a child of 50 ms; spawn: clone(CLONE_VFORK|CLONE_VM|SIGCHLD), the child execve(argv[0], x22, {0}); the parent's x0 its pid
spawn50:
	adrp	x22, av3
	add	x22, x22, :lo12:av3
spawn:	mov	x0, #0x4111
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x4, #0
	mov	x8, #220
	svc	#0
	cbz	x0, 4f
	ret
4:	mov	x0, x19
	mov	x1, x22
	adrp	x2, ev
	add	x2, x2, :lo12:ev
	mov	x8, #221
	svc	#0
	mov	x0, #99
	mov	x8, #93
	svc	#0
	// h: counts the signal; writes a byte to pfd when set
h:	adrp	x9, cnt
	add	x9, x9, :lo12:cnt
	ldr	x10, [x9]
	add	x10, x10, #1
	str	x10, [x9]
	ldr	x0, [x9, #8]
	cbz	x0, 5f
	mov	x1, x9
	mov	x2, #1
	mov	x8, #64
	svc	#0
5:	ret
restorer:
	mov	x8, #139
	svc	#0
msg:	.ascii	"done.\n"
	.balign	4
	.data
	.balign	8
cnt:	.quad	0
pfd:	.quad	0
word:	.quad	0
av2:	.quad	0, arg, 0
av3:	.quad	0, arg, arg, 0
av4:	.quad	0, arg, arg, arg, 0
ev:	.quad	0
act1:	.quad	h, 0x14000000, restorer, 0	// SA_RESTART | SA_RESTORER
act2:	.quad	h, 0x04000000, restorer, 0	// SA_RESTORER
act3:	.quad	h, 0x04000002, restorer, 0	// SA_NOCLDWAIT | SA_RESTORER
ign:	.quad	1, 0x04000000, restorer, 0	// SIG_IGN
arg:	.asciz	"s"
