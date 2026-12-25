# rv64i's program (emu-shared-atomics-1225): atomic instructions of two processes on one MAP_SHARED mapping of a file are atomic between them, as on the
# CPU: emu's AS.Swap, the host's compare-and-swap (a load and a store before, which lost a third of the additions without a word). The program
# starts itself again twice (clone CLONE_VM|CLONE_VFORK, execve) with a letter; each child maps the file, says at its letter's byte that it is there,
# waits for the other's (some 10 s at most: 42) and adds 1 100,000 times by amoadd.d (4), amoadd.w (5), lr.d and sc.d (6),
# lr.w and sc.w (7).
# The parent waits for both and holds each count to 200,000. The exit status 0, or the number of the step that
# failed (a child's own from 40). Its control: EMU_INJECT=torn, the load and the store again.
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
	# 1: the file, 4096 zeros, mapped
	li	s4, 1
	li	a2, 0x242
	call	open
	mv	s2, a0
	li	a1, 4096
	li	a7, 46
	ecall
	bnez	a0, fail
	call	map
	mv	s3, a0
	# 2, 3: the two children, each ended with 0
	li	s4, 2
	li	a1, 'a'
	call	child
	li	a1, 'b'
	call	child
	li	s4, 3
	call	reap
	call	reap
	# 4-7: the counts
	li	t1, 200000
	li	s4, 4
	ld	t0, 0(s3)
	bne	t0, t1, fail
	li	s4, 5
	lw	t0, 8(s3)
	bne	t0, t1, fail
	li	s4, 6
	ld	t0, 16(s3)
	bne	t0, t1, fail
	li	s4, 7
	lw	t0, 28(s3)
	bne	t0, t1, fail
	# 8: the file removed
	li	s4, 8
	li	a0, -100
	la	a1, name
	li	a2, 0
	li	a7, 35
	ecall
	bnez	a0, fail
	li	s4, 0
fail:	mv	a0, s4
out:	li	a7, 94
	ecall

# child: this program run with the letter a1
child:	la	t0, letter
	sb	a1, 0(t0)
	li	a0, 0x4111
	li	a1, 0
	li	a2, 0
	li	a3, 0
	li	a4, 0
	li	a7, 220
	ecall
	beqz	a0, exec
	bltz	a0, fail
	ret

exec:	mv	a0, s1
	la	a1, args
	sd	s1, 0(a1)
	la	t0, letter
	sd	t0, 8(a1)
	mv	a2, s10
	li	a7, 221
	ecall
	li	a0, 40
	j	out

# reap: a child waited for, its status 0
reap:	li	a0, -1
	la	a1, status
	li	a2, 0
	li	a3, 0
	li	a7, 260
	ecall
	bltz	a0, fail
	la	t0, status
	lw	t0, 0(t0)
	bnez	t0, fail
	ret

again:	ld	t0, 16(sp)
	lbu	s5, 0(t0)
	li	s4, 41
	li	a2, 2
	call	open
	mv	s2, a0
	call	map
	mv	s3, a0
	addi	t0, s3, 64
	add	t1, t0, s5
	li	t2, 1
	sb	t2, 0(t1)
	li	t1, 195			# the other letter, 'a' + 'b' - this one
	sub	t1, t1, s5
	add	t1, t1, t0
	li	s4, 42
	li	t3, 0x8000000
1:	addi	t3, t3, -1
	beqz	t3, fail
	lbu	t2, 0(t1)
	beqz	t2, 1b
	li	s6, 100000
	li	t1, 1
	addi	t2, s3, 8
	addi	t3, s3, 16
	addi	t4, s3, 28
2:	amoadd.d	t0, t1, (s3)
	amoadd.w	t0, t1, (t2)
3:	lr.d	t0, (t3)
	addi	t0, t0, 1
	sc.d	t5, t0, (t3)
	bnez	t5, 3b
4:	lr.w	t0, (t4)
	addiw	t0, t0, 1
	sc.w	t5, t0, (t4)
	bnez	t5, 4b
	addi	s6, s6, -1
	bnez	s6, 2b
	li	a0, 0
	j	out

# open: openat(AT_FDCWD, name, a2, 0600)
open:	li	a0, -100
	la	a1, name
	li	a3, 0x180
	li	a7, 56
	ecall
	bltz	a0, fail
	ret

# map: the file's 4096 bytes, readable and writable, shared
map:	li	a0, 0
	li	a1, 4096
	li	a2, 3
	li	a3, 1
	mv	a4, s2
	li	a5, 0
	li	a7, 222
	ecall
	bltz	a0, fail
	ret

	.data
name:	.asciz	"linux-shared-atomic.tmp"
letter:	.asciz	"a"
	.balign	8
args:	.dword	0, 0, 0
status:	.dword	0
