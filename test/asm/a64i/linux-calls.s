# a64i's program (a64i-calls-1225): the calls crt answers that emu's arm64 table lacked (ENOSYS before), and a64i's and emu's answers
# made Linux 7.3's: getresuid and getresgid 0; sync 0; rt_sigpending of 8 bytes 0, of 9 EINVAL (a64i's own signals); faccessat2 of "."
# 0, an unknown flag EINVAL; renameat2 of no file ENOENT, an unknown flag EINVAL (before the lookup); getrusage of RUSAGE_SELF 0, of 5
# EINVAL; sysinfo 0; preadv, pwritev, preadv2 and pwritev2 of a descriptor not open EBADF; wait4 with option 0x100 and waitid with 0x104
# EINVAL (emu's: ECHILD); tkill of thread 0 and tgkill of group 0 EINVAL (a64i's: ESRCH); a pipe's write of a buffer whose end runs into
# an unmapped page EFAULT (emu's: the mapped part's 96)
# with: lib/out.s
# exit: 0
# stdout: "0000000000000000\n"
# stdout: "0000000000000000\n"
# stdout: "0000000000000000\n"
# stdout: "0000000000000000\n"
# stdout: "ffffffffffffffea\n"
# stdout: "0000000000000000\n"
# stdout: "ffffffffffffffea\n"
# stdout: "fffffffffffffffe\n"
# stdout: "ffffffffffffffea\n"
# stdout: "0000000000000000\n"
# stdout: "ffffffffffffffea\n"
# stdout: "0000000000000000\n"
# stdout: "fffffffffffffff7\n"
# stdout: "fffffffffffffff7\n"
# stdout: "fffffffffffffff7\n"
# stdout: "fffffffffffffff7\n"
# stdout: "ffffffffffffffea\n"
# stdout: "ffffffffffffffea\n"
# stdout: "ffffffffffffffea\n"
# stdout: "ffffffffffffffea\n"
# stdout: "fffffffffffffff2\n"
# stdout: "done.\n"
	.text
	.globl	_start
_start:
	sub	sp, sp, #4096
	mov	x21, sp
	// getresuid(sp, sp+4, sp+8), getresgid: 0
	mov	x0, x21
	add	x1, x21, #4
	add	x2, x21, #8
	mov	x8, #148
	svc	#0
	bl	put_hex
	mov	x0, x21
	add	x1, x21, #4
	add	x2, x21, #8
	mov	x8, #150
	svc	#0
	bl	put_hex
	// sync: 0
	mov	x8, #81
	svc	#0
	bl	put_hex
	// rt_sigpending(sp, 8): 0; (sp, 9): EINVAL
	mov	x0, x21
	mov	x1, #8
	mov	x8, #136
	svc	#0
	bl	put_hex
	mov	x0, x21
	mov	x1, #9
	mov	x8, #136
	svc	#0
	bl	put_hex
	// faccessat2(AT_FDCWD, ".", R_OK, 0): 0; flag 1: EINVAL
	mov	x0, #-100
	adr	x1, dot
	mov	x2, #4
	mov	x3, #0
	mov	x8, #439
	svc	#0
	bl	put_hex
	mov	x0, #-100
	adr	x1, dot
	mov	x2, #4
	mov	x3, #1
	mov	x8, #439
	svc	#0
	bl	put_hex
	// renameat2(AT_FDCWD, none, AT_FDCWD, none2, 0): ENOENT; flag 8: EINVAL
	mov	x0, #-100
	adr	x1, none
	mov	x2, #-100
	adr	x3, none2
	mov	x4, #0
	mov	x8, #276
	svc	#0
	bl	put_hex
	mov	x0, #-100
	adr	x1, none
	mov	x2, #-100
	adr	x3, none2
	mov	x4, #8
	mov	x8, #276
	svc	#0
	bl	put_hex
	// getrusage(RUSAGE_SELF, sp): 0; (5, sp): EINVAL
	mov	x0, #0
	add	x1, x21, #256
	mov	x8, #165
	svc	#0
	bl	put_hex
	mov	x0, #5
	add	x1, x21, #256
	mov	x8, #165
	svc	#0
	bl	put_hex
	// sysinfo(sp): 0
	add	x0, x21, #512
	mov	x8, #179
	svc	#0
	bl	put_hex
	// preadv, pwritev, preadv2, pwritev2 of descriptor 999 (the iovec at sp+64: sp, 8): EBADF
	add	x0, x21, #64
	str	x21, [x0]
	mov	x1, #8
	str	x1, [x0, #8]
	mov	x22, #69
	bl	vec
	mov	x22, #70
	bl	vec
	mov	x22, #286
	bl	vec
	mov	x22, #287
	bl	vec
	// wait4(-1, 0, 0x100, 0): EINVAL; waitid(P_ALL, 0, 0, 0x104): EINVAL
	mov	x0, #-1
	mov	x1, #0
	mov	x2, #0x100
	mov	x3, #0
	mov	x8, #260
	svc	#0
	bl	put_hex
	mov	x0, #0
	mov	x1, #0
	mov	x2, #0
	mov	x3, #0x104
	mov	x4, #0
	mov	x8, #95
	svc	#0
	bl	put_hex
	// tkill(0, 0): EINVAL; tgkill(0, 1, 0): EINVAL
	mov	x0, #0
	mov	x1, #0
	mov	x8, #130
	svc	#0
	bl	put_hex
	mov	x0, #0
	mov	x1, #1
	mov	x2, #0
	mov	x8, #131
	svc	#0
	bl	put_hex
	// a pipe (its descriptors at sp+128); two pages, the second unmapped (x20); write(pipe, x20 + 4096 - 96, 200): EFAULT
	add	x0, x21, #128
	mov	x1, #0
	mov	x8, #59
	svc	#0
	mov	x0, #0
	mov	x1, #8192
	mov	x2, #3
	mov	x3, #0x22
	mov	x4, #-1
	mov	x5, #0
	mov	x8, #222
	svc	#0
	mov	x20, x0
	add	x0, x20, #4096
	mov	x1, #4096
	mov	x8, #215
	svc	#0
	ldr	w0, [x21, #132]
	add	x1, x20, #4000
	mov	x2, #200
	mov	x8, #64
	svc	#0
	bl	put_hex
	add	sp, sp, #4096
	adr	x0, msg
	mov	x1, #6
	bl	put_str
	b	exit0
// vec: call x22(999, sp+64, 1, 0, 0, 0), its result printed
vec:
	mov	x23, x30
	mov	x0, #999
	add	x1, x21, #64
	mov	x2, #1
	mov	x3, #0
	mov	x4, #0
	mov	x5, #0
	mov	x8, x22
	svc	#0
	bl	put_hex
	mov	x30, x23
	ret
dot:	.asciz	"."
none:	.asciz	"a64i-calls.none"
none2:	.asciz	"a64i-calls.none2"
msg:	.ascii	"done.\n"
	.balign	4
