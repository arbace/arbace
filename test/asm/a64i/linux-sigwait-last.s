# a64i's program (crt-sigchld-2-1225): rt_sigtimedwait with no timeout takes a blocked signal whose last source its arrival ends: SIGCHLD at
# SA_NOCLDWAIT, of the one child, reaped as it ends, then SIGALRM of a setitimer that fires once. Each returned the signal's number; a64i
# saw no child and no timer left, called it a deadlock and ended the program (134). Then SIG_IGN and a child that runs: waitid with WNOHANG
# 0 and si_pid 0, and without it ECHILD when the child has ended (a64i's returned 0, the child's end). The children are the program itself
# again by execve, and end after 50 ms (3).
# with: lib/out.s
# lockstep: first-thread
# exit: 0
# stdout: "0000000000000011\n"
# stdout: "0000000000000003\n"
# stdout: "000000000000000e\n"
# stdout: "0000000000000000\n"
# stdout: "0000000000000000\n"
# stdout: "fffffffffffffff6\n"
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
	// rt_sigprocmask(SIG_BLOCK, {SIGCHLD, SIGALRM}, 0, 8)
	mov	x0, #0
	adrp	x1, both
	add	x1, x1, :lo12:both
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	// SIG_DFL with SA_NOCLDWAIT; a child; rt_sigtimedwait({SIGCHLD}, x21, 0, 8): 17, si_status 3
	adrp	x1, nocld
	add	x1, x1, :lo12:nocld
	bl	setact
	bl	spawn
	adrp	x0, chld
	add	x0, x0, :lo12:chld
	bl	take
	bl	put_hex
	ldr	w0, [x21, #24]
	bl	put_hex
	// setitimer(ITIMER_REAL, {{0, 0}, {0, 50000}}, 0); rt_sigtimedwait({SIGALRM}, x21, 0, 8): 14
	mov	x0, #0
	adrp	x1, once
	add	x1, x1, :lo12:once
	mov	x2, #0
	mov	x8, #103
	svc	#0
	adrp	x0, alrm
	add	x0, x0, :lo12:alrm
	bl	take
	bl	put_hex
	// SIG_IGN; a child; waitid(P_ALL, 0, x21, WEXITED | WNOHANG, 0): 0, si_pid 0; without WNOHANG: ECHILD
	adrp	x1, ign
	add	x1, x1, :lo12:ign
	bl	setact
	bl	spawn
	mov	x3, #5
	bl	wait
	bl	put_hex
	ldr	w0, [x21, #16]
	bl	put_hex
	mov	x3, #4
	bl	wait
	bl	put_hex
	add	sp, sp, #256
	adr	x0, msg
	mov	x1, #6
	bl	put_str
	b	exit0
	// setact: rt_sigaction(SIGCHLD, x1, 0, 8)
setact:	mov	x0, #17
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	ret
	// take: rt_sigtimedwait(x0, x21, 0, 8)
take:	mov	x1, x21
	mov	x2, #0
	mov	x3, #8
	mov	x8, #137
	svc	#0
	ret
	// wait: waitid(P_ALL, 0, x21, x3, 0)
wait:	mov	x0, #0
	mov	x1, #0
	mov	x2, x21
	mov	x4, #0
	mov	x8, #95
	svc	#0
	ret
	// spawn: clone(CLONE_VFORK|CLONE_VM|SIGCHLD), the child execve(argv[0], av2, {0})
spawn:	mov	x0, #0x4111
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0
	mov	x4, #0
	mov	x8, #220
	svc	#0
	cbz	x0, 1f
	ret
1:	mov	x0, x19
	adrp	x1, av2
	add	x1, x1, :lo12:av2
	adrp	x2, ev
	add	x2, x2, :lo12:ev
	mov	x8, #221
	svc	#0
	mov	x0, #99
	mov	x8, #93
	svc	#0
	// the child: nanosleep({0, 50000000}), exit 3
quick:	sub	sp, sp, #16
	str	xzr, [sp]
	movz	x1, #0xf080
	movk	x1, #0x2fa, lsl #16
	str	x1, [sp, #8]
	mov	x0, sp
	mov	x1, sp
	mov	x8, #101
	svc	#0
	mov	x0, #3
	mov	x8, #93
	svc	#0
restorer:
	mov	x8, #139
	svc	#0
msg:	.ascii	"done.\n"
	.balign	4
	.data
	.balign	8
both:	.quad	0x12000
chld:	.quad	0x10000
alrm:	.quad	0x2000
nocld:	.quad	0, 0x04000002, restorer, 0	// SA_NOCLDWAIT | SA_RESTORER
ign:	.quad	1, 0x04000000, restorer, 0	// SIG_IGN
once:	.quad	0, 0, 0, 50000
av2:	.quad	0, arg, 0
ev:	.quad	0
arg:	.asciz	"s"
