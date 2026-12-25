# rv64i's program (emu-top-1224): execve keeps the descriptors that are not close-on-exec, by their numbers, those above 2 too. A file at 3,
# its copy at 7 and a close-on-exec one at 9, a pipe at 4 and 5 with a byte in it; the program starts itself again (clone CLONE_VM|CLONE_VFORK,
# execve) with the letter c, which reads the pipe's byte, has no 9, writes C through 7 at the offset it shares, and execs itself with d, which
# writes D there; the parent waits and reads both from the file. The exit status 0, or the number of the failing step (the child's from 40).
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
	beq	s0, t0, again
	# 1: openat(AT_FDCWD, name, O_RDWR|O_CREAT|O_TRUNC, 0600) is 3; 2: "ab" written
	li	s4, 1
	li	a0, -100
	la	a1, name
	li	a2, 0x242
	li	a3, 0x180
	li	a7, 56
	ecall
	li	t0, 3
	bne	a0, t0, fail
	li	s4, 2
	la	a1, text
	li	a2, 2
	li	a7, 64
	ecall
	li	t0, 2
	bne	a0, t0, fail
	# 3: dup3(3, 7, 0); 4: dup3(3, 9, O_CLOEXEC); 5: pipe2 is 4 and 5, a byte in it
	li	s4, 3
	li	a0, 3
	li	a1, 7
	li	a2, 0
	li	a7, 24
	ecall
	li	t0, 7
	bne	a0, t0, fail
	li	s4, 4
	li	a0, 3
	li	a1, 9
	li	a2, 0x80000
	li	a7, 24
	ecall
	li	t0, 9
	bne	a0, t0, fail
	li	s4, 5
	la	a0, buf
	li	a1, 0
	li	a7, 59
	ecall
	bnez	a0, fail
	li	a0, 5
	la	a1, text
	li	a2, 1
	li	a7, 64
	ecall
	li	t0, 1
	bne	a0, t0, fail
	# 6: the child started; 7: its status 0; 8: the file "abCD"
	li	s4, 6
	li	a0, 0x4111
	li	a1, 0
	li	a2, 0
	li	a3, 0
	li	a4, 0
	li	a7, 220
	ecall
	beqz	a0, exec
	bltz	a0, fail
	li	s4, 7
	la	a1, buf
	li	a2, 0
	li	a3, 0
	li	a7, 260
	ecall
	bltz	a0, fail
	la	t0, buf
	lw	t1, 0(t0)
	bnez	t1, fail
	li	s4, 8
	li	a0, 3
	la	a1, buf
	li	a2, 8
	li	a3, 0
	li	a7, 67
	ecall
	li	t0, 4
	bne	a0, t0, fail
	la	t0, buf
	lw	t1, 0(t0)
	li	t2, 0x44436261
	bne	t1, t2, fail
	# 9: the file removed
	li	s4, 9
	li	a0, -100
	la	a1, name
	li	a2, 0
	li	a7, 35
	ecall
	bnez	a0, fail
	li	a0, 0
	j	out
fail:	mv	a0, s4
out:	li	a7, 94
	ecall

# exec: execve(argv[0], {argv[0], letter}, its own environment)
exec:
	mv	a0, s1
	la	a1, args
	sd	s1, 0(a1)
	la	t0, letter
	sd	t0, 8(a1)
	mv	a2, s10
	li	a7, 221
	ecall
	li	a0, 40
	j	out

again:
	ld	t0, 16(sp)
	lbu	s3, 0(t0)
	li	t0, 'd'
	beq	s3, t0, 1f
	# 41: the pipe's byte; 42: fcntl(9, F_GETFD) is -EBADF; 43: C written at 7
	li	s4, 41
	li	a0, 4
	la	a1, buf
	li	a2, 1
	li	a7, 63
	ecall
	li	t0, 1
	bne	a0, t0, fail
	li	s4, 42
	li	a0, 9
	li	a1, 1
	li	a2, 0
	li	a7, 25
	ecall
	li	t0, -9
	bne	a0, t0, fail
	li	s4, 43
	li	a0, 7
	la	a1, text+2
	li	a2, 1
	li	a7, 64
	ecall
	li	t0, 1
	bne	a0, t0, fail
	la	t0, letter
	li	t1, 'd'
	sb	t1, 0(t0)
	j	exec
	# 44: D written at 7, by the image the child's own execve started
1:	li	s4, 44
	li	a0, 7
	la	a1, text+3
	li	a2, 1
	li	a7, 64
	ecall
	li	t0, 1
	bne	a0, t0, fail
	li	a0, 0
	j	out

	.data
name:	.asciz	"linux-exec-fds.tmp"
letter:	.asciz	"c"
text:	.ascii	"abCD"
	.balign	8
buf:	.dword	0
args:	.dword	0, 0, 0
