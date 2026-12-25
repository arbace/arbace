# a64i's program (a64i-signals-1225): rt_sigtimedwait and rt_sigsuspend by a64i's own waits (ENOSYS before): SIGUSR1 and SIGUSR2 blocked,
# SIGUSR1 sent by tkill is taken by rt_sigtimedwait (10, its siginfo's si_signo 10 and si_code SI_TKILL), then none is pending (EAGAIN at
# a timeout of 0), a tv_nsec of 10^9 EINVAL; SIGUSR2 sent and rt_sigsuspend with an empty mask runs its handler and
# answers EINTR, the mask after it the old one (SIGUSR1 and SIGUSR2)
# with: lib/out.s
# exit: 0
# stdout: "000000000000000a\n"
# stdout: "000000000000000a\n"
# stdout: "fffffffffffffffa\n"
# stdout: "fffffffffffffff5\n"
# stdout: "ffffffffffffffea\n"
# stdout: "fffffffffffffffc\n"
# stdout: "000000000000000c\n"
# stdout: "0000000000000a00\n"
# stdout: "done.\n"
	.text
	.globl	_start
_start:
	sub	sp, sp, #512
	mov	x21, sp
	// the set {SIGUSR1, SIGUSR2} at x21+256, {SIGUSR1} at +264, 0 at +272; rt_sigprocmask(SIG_BLOCK, x21+256, 0, 8)
	mov	x0, #0xa00
	str	x0, [x21, #256]
	mov	x0, #0x200
	str	x0, [x21, #264]
	str	xzr, [x21, #272]
	str	xzr, [x21, #280]
	str	xzr, [x21, #288]
	mov	x0, #0
	add	x1, x21, #256
	mov	x2, #0
	mov	x3, #8
	mov	x8, #135
	svc	#0
	// rt_sigaction(SIGUSR2, act, 0, 8)
	mov	x0, #12
	adrp	x1, act
	add	x1, x1, :lo12:act
	mov	x2, #0
	mov	x3, #8
	mov	x8, #134
	svc	#0
	// tkill(gettid(), SIGUSR1); rt_sigtimedwait({SIGUSR1}, x21, 0, 8): 10, si_signo 10, si_code SI_TKILL
	mov	x8, #178
	svc	#0
	mov	x22, x0
	mov	x1, #10
	mov	x8, #130
	svc	#0
	add	x0, x21, #264
	mov	x1, x21
	mov	x2, #0
	mov	x3, #8
	mov	x8, #137
	svc	#0
	bl	put_hex
	ldrsw	x0, [x21]
	bl	put_hex
	ldrsw	x0, [x21, #8]
	bl	put_hex
	// a timeout of 0 (x21+280: 0, 0): EAGAIN; tv_nsec 10^9: EINVAL
	add	x0, x21, #264
	mov	x1, #0
	add	x2, x21, #280
	mov	x3, #8
	mov	x8, #137
	svc	#0
	bl	put_hex
	movz	x0, #0xca00
	movk	x0, #0x3b9a, lsl #16
	str	x0, [x21, #288]
	add	x0, x21, #264
	mov	x1, #0
	add	x2, x21, #280
	mov	x3, #8
	mov	x8, #137
	svc	#0
	bl	put_hex
	// tkill(tid, SIGUSR2); rt_sigsuspend({}, 8): the handler (its signal at x21+200), EINTR; the mask after it
	mov	x0, x22
	mov	x1, #12
	mov	x8, #130
	svc	#0
	add	x0, x21, #272
	mov	x1, #8
	mov	x8, #133
	svc	#0
	bl	put_hex
	ldr	x0, [x21, #200]
	bl	put_hex
	mov	x0, #0
	mov	x1, #0
	add	x2, x21, #296
	mov	x3, #8
	mov	x8, #135
	svc	#0
	ldr	x0, [x21, #296]
	bl	put_hex
	add	sp, sp, #512
	adr	x0, msg
	mov	x1, #6
	bl	put_str
	b	exit0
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
