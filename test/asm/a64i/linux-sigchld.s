# a64i's program (crt-dirfd-1225): SIGCHLD at a child's end, a timeout of INT64_MAX seconds, a real-time signal sent twice and a
# thread's own signal before the process's. SIGUSR1, SIGUSR2, SIGALRM, SIGCHLD and 34 blocked: ITIMER_REAL at 20 ms and rt_sigtimedwait
# for SIGALRM with {INT64_MAX, 999999999} takes it (14; a64i's nanoseconds overflowed: EAGAIN at once); kill(getpid(), 34) twice is
# taken twice (34, 34, then EAGAIN; a64i kept one); kill's SIGUSR1 and tkill's SIGUSR2 are taken SIGUSR2 first (Linux's private queue
# first; a64i took the lowest). A vfork child that sleeps 20 ms and exits 5: rt_sigtimedwait for SIGCHLD takes it (17, CLD_EXITED,
# si_status 5, si_pid the child's); a SIGCHLD handler and a child that exits 6: rt_sigsuspend runs it (EINTR, 17); wait4 reaps the
# two (0x500, 0x600) and then ECHILD; SIGCHLD SIG_IGN and a child that exits 7: wait4 ECHILD, the child reaped by itself. a64i sent
# no SIGCHLD: the first wait was EAGAIN, the second never ended. The lockstep ends at the first clone (a child's, as a thread's).
# with: lib/out.s
# lockstep: first-thread
# exit: 0
# stdout: "000000000000000e\n"
# stdout: "0000000000000022\n"
# stdout: "0000000000000022\n"
# stdout: "fffffffffffffff5\n"
# stdout: "000000000000000c\n"
# stdout: "000000000000000a\n"
# stdout: "0000000000000011\n"
# stdout: "0000000000000001\n"
# stdout: "0000000000000005\n"
# stdout: "0000000000000001\n"
# stdout: "fffffffffffffffc\n"
# stdout: "0000000000000011\n"
# stdout: "0000000000000500\n"
# stdout: "0000000000000600\n"
# stdout: "fffffffffffffff6\n"
# stdout: "fffffffffffffff6\n"
# stdout: "done.\n"
	.text
	.globl	_start
_start:
	sub	sp, sp, #512
	mov	x21, sp
	// the sets: blocked at +256, {SIGALRM} +264, {34} +272, {SIGUSR1, SIGUSR2} +280, {SIGCHLD} +288, {} +296
	movz	x0, #0x2a00
	movk	x0, #0x1, lsl #16
	movk	x0, #0x2, lsl #32
	str	x0, [x21, #256]
	mov	x0, #0x2000
	str	x0, [x21, #264]
	movz	x0, #2, lsl #32
	str	x0, [x21, #272]
	mov	x0, #0xa00
	str	x0, [x21, #280]
	mov	x0, #0x10000
	str	x0, [x21, #288]
	str	xzr, [x21, #296]
	// the timespecs: {0, 0} +304, {INT64_MAX, 999999999} +320, {5, 0} +336, the child's {0, 20 ms} +384; the itimerval {0, 0, 0, 20000} +352
	str	xzr, [x21, #304]
	str	xzr, [x21, #312]
	movn	x0, #0
	lsr	x0, x0, #1
	str	x0, [x21, #320]
	movz	x0, #0xc9ff
	movk	x0, #0x3b9a, lsl #16
	str	x0, [x21, #328]
	mov	x0, #5
	str	x0, [x21, #336]
	str	xzr, [x21, #344]
	str	xzr, [x21, #352]
	str	xzr, [x21, #360]
	str	xzr, [x21, #368]
	movz	x0, #20000
	str	x0, [x21, #376]
	str	xzr, [x21, #384]
	movz	x0, #0x2d00
	movk	x0, #0x131, lsl #16
	str	x0, [x21, #392]
	// rt_sigprocmask(SIG_BLOCK, blocked, 0, 8)
	mov	x0, #0
	add	x1, x21, #256
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	// setitimer(ITIMER_REAL, 20 ms, 0); rt_sigtimedwait({SIGALRM}, 0, {INT64_MAX, 999999999}, 8): 14
	mov	x0, #0
	add	x1, x21, #352
	mov	x2, #0
	mov	x8, #103
	svc	#0
	add	x0, x21, #264
	mov	x1, #0
	add	x2, x21, #320
	mov	x3, #8
	mov	x8, #137
	svc	#0
	bl	put_hex
	// kill(getpid(), 34) twice; rt_sigtimedwait({34}, 0, {0, 0}, 8) three times: 34, 34, EAGAIN
	mov	x8, #172
	svc	#0
	mov	x22, x0
	mov	x1, #34
	mov	x8, #129
	svc	#0
	mov	x0, x22
	mov	x1, #34
	mov	x8, #129
	svc	#0
	mov	x19, #3
1:	add	x0, x21, #272
	mov	x1, #0
	add	x2, x21, #304
	mov	x3, #8
	mov	x8, #137
	svc	#0
	bl	put_hex
	subs	x19, x19, #1
	b.ne	1b
	// kill(getpid(), SIGUSR1); tkill(gettid(), SIGUSR2); rt_sigtimedwait({SIGUSR1, SIGUSR2}) twice: 12, then 10
	mov	x0, x22
	mov	x1, #10
	mov	x8, #129
	svc	#0
	mov	x8, #178
	svc	#0
	mov	x1, #12
	mov	x8, #130
	svc	#0
	mov	x19, #2
2:	add	x0, x21, #280
	mov	x1, #0
	add	x2, x21, #304
	mov	x3, #8
	mov	x8, #137
	svc	#0
	bl	put_hex
	subs	x19, x19, #1
	b.ne	2b
	// a vfork child that sleeps 20 ms and exits 5; rt_sigtimedwait({SIGCHLD}, x21, {5, 0}, 8): 17, si_code 1, si_status 5, si_pid the child's
	mov	x20, #5
	bl	child
	mov	x23, x0
	add	x0, x21, #288
	mov	x1, x21
	add	x2, x21, #336
	mov	x3, #8
	mov	x8, #137
	svc	#0
	bl	put_hex
	ldrsw	x0, [x21, #8]
	bl	put_hex
	ldrsw	x0, [x21, #24]
	bl	put_hex
	ldrsw	x0, [x21, #16]
	cmp	x0, x23
	cset	x0, eq
	bl	put_hex
	// rt_sigaction(SIGCHLD, h); a child that exits 6 at once; rt_sigsuspend({}, 8): EINTR, the handler's 17
	mov	x0, #17
	adrp	x1, act
	add	x1, x1, :lo12:act
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	mov	x20, #6
	bl	child
	mov	x24, x0
	add	x0, x21, #296
	mov	x1, #8
	mov	x8, #133
	svc	#0
	bl	put_hex
	ldr	x0, [x21, #200]
	bl	put_hex
	// wait4(first, x21+208, 0, 0), wait4(-1, x21+216, 0, 0): 0x500, 0x600; wait4(-1, 0, 0, 0): ECHILD
	mov	x0, x23
	add	x1, x21, #208
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	ldr	w0, [x21, #208]
	bl	put_hex
	movn	x0, #0
	add	x1, x21, #216
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	ldr	w0, [x21, #216]
	bl	put_hex
	movn	x0, #0
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	bl	put_hex
	// SIGCHLD SIG_IGN; a child that exits 7; wait4(-1, 0, 0, 0): ECHILD, the child reaped by itself
	mov	x0, #17
	adrp	x1, ign
	add	x1, x1, :lo12:ign
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	mov	x20, #7
	bl	child
	movn	x0, #0
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x8, #260
	svc	#0
	bl	put_hex
	add	sp, sp, #512
	adr	x0, msg
	mov	x1, #6
	bl	put_str
	b	exit0
	// child: clone(CLONE_VFORK|CLONE_VM|SIGCHLD, 0, 0, 0, 0), the child sleeping 20 ms when x20 is 5, then exit(x20); the parent's x0 its pid
child:
	mov	x0, #0x4111
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x4, #0
	mov	x8, #220
	svc	#0
	cbz	x0, 3f
	ret
3:	cmp	x20, #5
	b.ne	4f
	add	x0, x21, #384
	mov	x1, #0
	mov	x8, #101
	svc	#0
4:	mov	x0, x20
	mov	x8, #93
	svc	#0
h:
	str	x0, [x21, #200]
	ret
restorer:
	mov	x8, #139
	svc	#0
msg:	.ascii	"done.\n"
	.balign	4
	.data
	.balign	8
act:	.quad	h, 0x04000000, restorer, 0	// SA_RESTORER
ign:	.quad	1, 0x04000000, restorer, 0	// SIG_IGN
