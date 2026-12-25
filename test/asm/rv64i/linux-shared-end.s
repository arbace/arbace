# rv64i's program (emu-shared-map-1224): what a process stores through a MAP_SHARED file mapping is the file's at its end, with no msync
# and no munmap. The program starts itself again (clone CLONE_VM|CLONE_VFORK, execve) with a letter: e maps the file, closes it, stores a byte at
# 0 and exits; s stores one at 1 and dies of SIGSEGV; x stores one at 2 and execs itself with r, which reads it from the file and stores another
# over it. The parent waits for each and reads the file. The exit status 0, or the number of the failing step (a child's own steps from 40). Its control
# (linux_programs.bash) runs it with EMU_INJECT=private, the file mapped MAP_PRIVATE: the first child's byte is not in the file, step 5.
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
	# 1: openat(AT_FDCWD, name, O_RDWR|O_CREAT|O_TRUNC, 0600); 2: ftruncate to 4096
	li	s4, 1
	li	a2, 0x242
	call	open
	bltz	a0, fail
	mv	s2, a0
	li	s4, 2
	li	a1, 4096
	li	a7, 46
	ecall
	bnez	a0, fail
	# 3-5: e: started, its status 0, the file's first byte
	li	s4, 3
	li	a0, 'e'
	li	a1, 0
	li	s5, 0
	li	s6, 'E'
	call	child
	# 6-8: s: started, its status SIGSEGV's, the second byte
	li	a0, 's'
	li	a1, 11
	li	s5, 1
	li	s6, 'S'
	call	child
	# 9-11: x: started, r's status 0, the third byte r's
	li	a0, 'x'
	li	a1, 0
	li	s5, 2
	li	s6, 'R'
	call	child
	# 12: the file removed
	li	s4, 12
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

# child: this program run with the letter a0, waited for: its wait status a1, the file's byte at s5 s6; three steps from s4 on
child:
	mv	s7, ra
	mv	s8, a1
	la	t0, letter
	sb	a0, 0(t0)
	li	a0, 0x4111
	li	a1, 0
	li	a2, 0
	li	a3, 0
	li	a4, 0
	li	a7, 220
	ecall
	beqz	a0, exec
	bltz	a0, fail
	addi	s4, s4, 1
	la	a1, status
	li	a2, 0
	li	a3, 0
	li	a7, 260
	ecall
	bltz	a0, fail
	la	t0, status
	lw	t1, 0(t0)
	andi	t1, t1, -129
	bne	t1, s8, fail
	addi	s4, s4, 1
	mv	a0, s5
	call	byte
	bne	a0, s6, fail
	addi	s4, s4, 1
	mv	ra, s7
	ret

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
	li	s4, 41
	li	a2, 2
	call	open
	bltz	a0, fail
	mv	s2, a0
	li	s4, 42
	li	a0, 0
	li	a1, 4096
	li	a2, 3
	li	a3, 1
	mv	a4, s2
	li	a5, 0
	li	a7, 222
	ecall
	bltz	a0, fail
	mv	s9, a0
	li	s4, 43
	li	t0, 'r'
	bne	s3, t0, 1f
	li	a0, 2
	call	byte
	li	t0, 'X'
	bne	a0, t0, fail
	li	t0, 'R'
	sb	t0, 2(s9)
	li	a0, 0
	j	out
1:	mv	a0, s2
	li	a7, 57
	ecall
	bnez	a0, fail
	li	t0, 'e'
	bne	s3, t0, 2f
	li	t0, 'E'
	sb	t0, 0(s9)
	li	a0, 0
	j	out
2:	li	t0, 's'
	bne	s3, t0, 3f
	li	t0, 'S'
	sb	t0, 1(s9)
	sb	t0, 0(zero)
	li	a0, 44
	j	out
3:	li	t0, 'X'
	sb	t0, 2(s9)
	la	t0, letter
	li	t1, 'r'
	sb	t1, 0(t0)
	j	exec

# open: openat(AT_FDCWD, name, a2, 0600)
open:
	li	a0, -100
	la	a1, name
	li	a3, 0x180
	li	a7, 56
	ecall
	ret

# byte: the byte of s2's file at a0 (pread64)
byte:
	mv	a3, a0
	mv	a0, s2
	la	a1, buf
	li	a2, 1
	li	a7, 67
	ecall
	la	t0, buf
	lbu	a0, 0(t0)
	ret

	.data
name:	.asciz	"linux-shared-end.tmp"
letter:	.asciz	"e"
buf:	.byte	0
	.balign	8
args:	.dword	0, 0, 0
status:	.dword	0
