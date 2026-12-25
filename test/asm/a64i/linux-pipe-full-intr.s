# a64i's program (crt-dir-share-1225): a write that waits on a full pipe is ended by SIGALRM's handler without SA_RESTART, as Linux's
# pipe_write answers: EINTR when it moved nothing, after a child (vfork and execve of the program itself) started with the pipe's end
# and after O_NONBLOCK was set and cleared; its count, 100, when the pipe had room for 100 bytes of the 4196 asked. Then the three
# handler's runs. a64i's write waited for good on the host's pipe, where no timer of the machine's fired.
# with: lib/out.s
# lockstep: first-thread
# exit: 0
# stdout: "0000000000010000\n"
# stdout: "fffffffffffffffc\n"
# stdout: "0000000000010000\n"
# stdout: "fffffffffffffffc\n"
# stdout: "000000000000ff9c\n"
# stdout: "0000000000000064\n"
# stdout: "0000000000000003\n"
# stdout: "done.\n"
	.text
	.globl	_start
_start:
	ldr	x0, [sp]
	ldr	x19, [sp, #8]
	cmp	x0, #2
	b.eq	quick
	adrp	x9, av
	add	x9, x9, :lo12:av
	str	x19, [x9]
	// rt_sigaction(SIGALRM, act, 0, 8); pipe2(fds, 0)
	mov	x0, #14
	adr	x1, act
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	adrp	x0, fds
	add	x0, x0, :lo12:fds
	mov	x1, #0
	mov	x8, #59
	svc	#0
	adrp	x9, fds
	add	x9, x9, :lo12:fds
	ldr	w20, [x9]
	ldr	w21, [x9, #4]
	// first a child that has the pipe's end (vfork, execve of the program itself) started and ended: the lockstep ends at its clone,
	// before a call a signal interrupts (the native's -ERESTARTSYS at the call's stop is no answer a64i takes)
	mov	x0, #0x4111
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x4, #0
	mov	x8, #220
	svc	#0
	cbz	x0, child
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	// O_NONBLOCK set and cleared; the pipe filled (65536), then a write of 1 that the timer's signal ends
	mov	x0, x21
	mov	x1, #4
	mov	x2, #0x800
	mov	x8, #25
	svc	#0
	mov	x0, x21
	mov	x1, #4
	mov	x2, #0
	mov	x8, #25
	svc	#0
	mov	x2, #0x10000
	bl	put
	bl	put_hex
	bl	arm
	mov	x2, #1
	bl	put
	bl	put_hex
	// the pipe filled again, then a write of 4096
	bl	drain
	mov	x2, #0x10000
	bl	put
	bl	put_hex
	bl	arm
	mov	x2, #4096
	bl	put
	bl	put_hex
	// room for 100 bytes: a write of 4196 moves them and then waits
	bl	drain
	mov	x2, #65436
	bl	put
	bl	put_hex
	bl	arm
	mov	x2, #4196
	bl	put
	bl	put_hex
	adrp	x9, cnt
	add	x9, x9, :lo12:cnt
	ldr	x0, [x9]
	bl	put_hex
	adr	x0, msg
	mov	x1, #6
	bl	put_str
	b	exit0
child:	mov	x0, x19
	adrp	x1, av
	add	x1, x1, :lo12:av
	adrp	x2, ev
	add	x2, x2, :lo12:ev
	mov	x8, #221
	svc	#0
	mov	x0, #99
	mov	x8, #93
	svc	#0
quick:	mov	x0, #0
	mov	x8, #93
	svc	#0
	// put: write(w, buf, x2)
put:	mov	x0, x21
	adrp	x1, buf
	add	x1, x1, :lo12:buf
	mov	x8, #64
	svc	#0
	ret
	// arm: setitimer(ITIMER_REAL, {0, 0, 0, 50000}, 0)
arm:	mov	x0, #0
	adr	x1, itv
	mov	x2, #0
	mov	x8, #103
	svc	#0
	ret
	// drain: the read end made O_NONBLOCK, read till EAGAIN, made blocking again
drain:	mov	x22, x30
	mov	x0, x20
	mov	x1, #4
	mov	x2, #0x800
	mov	x8, #25
	svc	#0
1:	mov	x0, x20
	adrp	x1, buf
	add	x1, x1, :lo12:buf
	mov	x2, #0x10000
	mov	x8, #63
	svc	#0
	cmp	x0, #0
	b.gt	1b
	mov	x0, x20
	mov	x1, #4
	mov	x2, #0
	mov	x8, #25
	svc	#0
	mov	x30, x22
	ret
	// h: counts the signal
h:	adrp	x9, cnt
	add	x9, x9, :lo12:cnt
	ldr	x10, [x9]
	add	x10, x10, #1
	str	x10, [x9]
	ret
restorer:
	mov	x8, #139
	svc	#0
msg:	.ascii	"done.\n"
	.balign	8
act:	.quad	h, 0x04000000, restorer, 0	// SA_RESTORER
itv:	.quad	0, 0, 0, 50000
	.data
	.balign	8
cnt:	.quad	0
fds:	.quad	0
av:	.quad	0, arg, 0
ev:	.quad	0
arg:	.asciz	"s"
	.balign	8
buf:	.space	65536
