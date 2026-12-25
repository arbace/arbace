# rv64i's program (emu-signals-1224): execve keeps the signal mask, the pending signals, a pipe's O_NONBLOCK and an O_PATH descriptor. SIGUSR1
# blocked and sent; a pipe with O_NONBLOCK at 3 and 4; "." with O_PATH at 5; then the program starts itself again with an argument, and the image finds
# 40 the mask, 41 the read of the empty pipe EAGAIN, 42 O_NONBLOCK and 43 O_PATH among the flags, 44 a file opened by the O_PATH descriptor, 45 SIGUSR1
# pending: its handler runs once it is unblocked. Before, the mask and the signal were lost, the read waited for good and 5 was closed.
# crt-wait-forever-1224: a symlink of target "." opened as itself (O_PATH | O_NOFOLLOW) at 6 and its name removed: 46 readlinkat(6, "") its
# target, 47 fstat a symlink with no name left (both ENOENT before). The exit status 0, or the number of the failing step.
# exit: 0
	.text
	.globl	_start
_start:
	ld	s0, 0(sp)
	ld	s1, 8(sp)
	slli	s10, s0, 3
	add	s10, s10, sp
	addi	s10, s10, 16
	li	t0, 2
	beq	s0, t0, image
	# 1: SIGUSR1 blocked, sent; 2: the pipe; 3: the directory; 4: execve
	li	s4, 1
	li	a0, 0
	la	a1, usr1
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	bnez	a0, fail
	li	a7, 172
	ecall
	li	a1, 10
	li	a7, 129
	ecall
	bnez	a0, fail
	li	s4, 2
	la	a0, buf
	li	a1, 0x800
	li	a7, 59
	ecall
	bnez	a0, fail
	li	s4, 3
	li	a0, -100
	la	a1, dot
	li	a2, 0x200000
	li	a3, 0
	li	a7, 56
	ecall
	li	t0, 5
	bne	a0, t0, fail
	li	s4, 5				# the symlink: an old one removed, made, opened, removed
	li	a0, -100
	la	a1, link
	li	a2, 0
	li	a7, 35
	ecall
	la	a0, dot
	li	a1, -100
	la	a2, link
	li	a7, 36
	ecall
	bnez	a0, fail
	li	a0, -100
	la	a1, link
	li	a2, 0x220000
	li	a3, 0
	li	a7, 56
	ecall
	li	t0, 6
	bne	a0, t0, fail
	li	a0, -100
	la	a1, link
	li	a2, 0
	li	a7, 35
	ecall
	bnez	a0, fail
	li	s4, 4
	mv	a0, s1
	la	a1, args
	sd	s1, 0(a1)
	la	t0, dot
	sd	t0, 8(a1)
	mv	a2, s10
	li	a7, 221
	ecall
	j	fail
image:
	li	s4, 40
	li	a0, 0
	li	a1, 0
	la	a2, buf
	li	a3, 8
	li	a7, 135
	ecall
	bnez	a0, fail
	la	t0, buf
	ld	t0, 0(t0)
	li	t1, 0x200
	bne	t0, t1, fail
	li	s4, 41
	li	a0, 3
	la	a1, buf
	li	a2, 1
	li	a7, 63
	ecall
	li	t0, -11
	bne	a0, t0, fail
	li	s4, 42
	li	a0, 3
	li	a1, 3
	li	a7, 25
	ecall
	li	t0, 0x800
	and	a0, a0, t0
	beqz	a0, fail
	li	s4, 43
	li	a0, 5
	li	a1, 3
	li	a7, 25
	ecall
	li	t0, 0x200000
	and	a0, a0, t0
	beqz	a0, fail
	li	s4, 44
	li	a0, 5
	la	a1, dot
	li	a2, 0x10000
	li	a3, 0
	li	a7, 56
	ecall
	bltz	a0, fail
	li	s4, 45
	li	a0, 10
	la	a1, act
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	li	a0, 1
	la	a1, usr1
	li	a2, 0
	li	a3, 8
	li	a7, 135
	ecall
	bnez	a0, fail
	la	t0, count
	ld	t0, 0(t0)
	li	t1, 1
	bne	t0, t1, fail
	li	s4, 46
	li	a0, 6
	la	a1, none
	la	a2, stat
	li	a3, 8
	li	a7, 78
	ecall
	li	t0, 1
	bne	a0, t0, fail
	la	t0, stat
	lbu	t0, 0(t0)
	li	t1, 46				# "."
	bne	t0, t1, fail
	li	s4, 47
	li	a0, 6
	la	a1, stat
	li	a7, 80
	ecall
	bnez	a0, fail
	la	t0, stat
	lwu	t1, 16(t0)			# st_mode: S_IFLNK
	li	t2, 0xf000
	and	t1, t1, t2
	li	t2, 0xa000
	bne	t1, t2, fail
	lwu	t1, 20(t0)			# st_nlink
	bnez	t1, fail
	li	a0, 0
	j	out
fail:	mv	a0, s4
out:	li	a7, 94
	ecall
handler:
	la	t0, count
	ld	t1, 0(t0)
	addi	t1, t1, 1
	sd	t1, 0(t0)
	ret

	.data
	.balign	8
act:	.quad	handler
	.quad	0
	.quad	0
usr1:	.quad	0x200
count:	.quad	0
buf:	.quad	0
stat:	.zero	144
args:	.quad	0, 0, 0
dot:	.asciz	"."
link:	.asciz	"exec-signals.link"
none:	.asciz	""
