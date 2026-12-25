# rv64i's program (emu-host-map-1225; emu's kernel over crt's): a MAP_SHARED mapping of a file is the file itself, the host's own mapping
# (ARS93 (a) had it a copy, written back at msync, munmap and the end). A file of 8192 bytes, mapped twice whole, p and q: a byte stored through p, the
# file cut shorter and made longer, is 0 in p and in the file (5, 6); a byte stored, then pwrite64 over it, is the pwrite64's in both (7, 8); each
# mapping shows the other's store, the file both at once (9-11). Cut to 100 bytes: the rest of its page reads 0 (12), a load and a store in the page past
# it raise SIGBUS, si_code BUS_ADRERR and the address given (13, 14), pread64 into it answers EFAULT (15); longer again, it is there (16).
# MADV_DONTNEED keeps the file's bytes (17). The program started again with a letter (clone CLONE_VM|CLONE_VFORK, execve) maps the file, stores a byte
# and kills itself, SIGKILL: its byte is in the file and in p (18-20). Mapped to be run too: an instruction
# stored, run, stored over there and then through p, run each time (21). The exit status 0, or the number of the step that failed. Its control:
# mapped MAP_PRIVATE (EMU_INJECT=private).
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
	li	s4, 1
	li	a2, 0x242
	call	open
	mv	s2, a0
	li	s4, 2
	li	a1, 8192
	call	cut
	li	s4, 3
	li	a2, 3
	call	map
	mv	s3, a0
	li	s4, 4
	li	a2, 3
	call	map
	mv	s5, a0
	# 5, 6: a store, the file shorter and longer
	li	s4, 5
	li	t1, 5000
	add	t1, t1, s3
	li	t0, 'A'
	sb	t0, 0(t1)
	li	a1, 4096
	call	cut
	li	a1, 8192
	call	cut
	li	t1, 5000
	add	t1, t1, s3
	lbu	t0, 0(t1)
	li	t1, 0
	bne	t0, t1, fail
	li	s4, 6
	li	a3, 5000
	call	byte
	li	t1, 0
	bne	a0, t1, fail
	# 7, 8: a store, a pwrite64 over it
	li	s4, 7
	li	t1, 10
	add	t1, t1, s3
	li	t0, 'A'
	sb	t0, 0(t1)
	mv	a0, s2
	la	a1, b
	li	a2, 1
	li	a3, 10
	li	a7, 68
	ecall
	li	t0, 1
	bne	a0, t0, fail
	li	t1, 10
	add	t1, t1, s3
	lbu	t0, 0(t1)
	li	t1, 'B'
	bne	t0, t1, fail
	li	s4, 8
	li	a3, 10
	call	byte
	li	t1, 'B'
	bne	a0, t1, fail
	# 9-11: two mappings and the file
	li	s4, 9
	li	t1, 20
	add	t1, t1, s3
	li	t0, 'D'
	sb	t0, 0(t1)
	li	t1, 20
	add	t1, t1, s5
	lbu	t0, 0(t1)
	li	t1, 'D'
	bne	t0, t1, fail
	li	s4, 10
	li	t1, 21
	add	t1, t1, s5
	li	t0, 'E'
	sb	t0, 0(t1)
	li	t1, 21
	add	t1, t1, s3
	lbu	t0, 0(t1)
	li	t1, 'E'
	bne	t0, t1, fail
	li	s4, 11
	li	a3, 20
	call	byte
	li	t1, 'D'
	bne	a0, t1, fail
	# 12-15: past the file's end
	li	s4, 12
	li	a1, 100
	call	cut
	li	t1, 200
	add	t1, t1, s3
	lbu	t0, 0(t1)
	li	t1, 0
	bne	t0, t1, fail
	li	a0, 7			# rt_sigaction(SIGBUS, act, 0, 8)
	la	a1, act
	li	a2, 0
	li	a3, 8
	li	a7, 134
	ecall
	bnez	a0, fail
	li	s4, 13
	la	t0, 1f
	la	t1, next
	sd	t0, 0(t1)
	li	s6, 4096
	add	s6, s6, s3
	lbu	t0, 0(s6)
1:	call	bus
	li	s4, 14
	la	t0, 1f
	la	t1, next
	sd	t0, 0(t1)
	li	s6, 5000
	add	s6, s6, s5
	sb	zero, 0(s6)
1:	call	bus
	li	s4, 15
	mv	a0, s2
	li	a1, 4096
	add	a1, a1, s3
	li	a2, 1
	li	a3, 0
	li	a7, 67
	ecall
	li	t0, -14
	bne	a0, t0, fail
	# 16: the page there again
	li	s4, 16
	li	a1, 8192
	call	cut
	li	t1, 4096
	add	t1, t1, s3
	lbu	t0, 0(t1)
	li	t1, 0
	bne	t0, t1, fail
	li	t1, 4097
	add	t1, t1, s5
	li	t0, 'G'
	sb	t0, 0(t1)
	li	t1, 4097
	add	t1, t1, s3
	lbu	t0, 0(t1)
	li	t1, 'G'
	bne	t0, t1, fail
	# 17: madvise(q, 8192, MADV_DONTNEED)
	li	s4, 17
	mv	a0, s5
	li	a1, 8192
	li	a2, 4
	li	a7, 233
	ecall
	bnez	a0, fail
	li	t1, 4097
	add	t1, t1, s5
	lbu	t0, 0(t1)
	li	t1, 'G'
	bne	t0, t1, fail
	# 18-20: the killed run
	li	s4, 18
	li	a0, 0x4111
	li	a1, 0
	li	a2, 0
	li	a3, 0
	li	a4, 0
	li	a7, 220
	ecall
	beqz	a0, exec
	bltz	a0, fail
	la	a1, status
	li	a2, 0
	li	a3, 0
	li	a7, 260
	ecall
	bltz	a0, fail
	la	t0, status
	lw	t0, 0(t0)
	li	t1, 9
	bne	t0, t1, fail
	li	s4, 19
	li	a3, 3000
	call	byte
	li	t1, 'K'
	bne	a0, t1, fail
	li	s4, 20
	li	t1, 3000
	add	t1, t1, s3
	lbu	t0, 0(t1)
	li	t1, 'K'
	bne	t0, t1, fail
	# 21: code in the file: li a0, 1; ret, then its 1 made 2 there and 3 through p
	li	s4, 21
	li	a2, 7
	call	map
	mv	s6, a0
	li	t0, 0x00100513
	sw	t0, 64(s6)
	li	t0, 0x00008067
	sw	t0, 68(s6)
	fence.i
	addi	s7, s6, 64
	jalr	s7
	li	t0, 1
	bne	a0, t0, fail
	li	t0, 0x00200513
	sw	t0, 64(s6)
	fence.i
	jalr	s7
	li	t0, 2
	bne	a0, t0, fail
	li	t0, 0x00300513
	sw	t0, 64(s3)
	fence.i
	jalr	s7
	li	t0, 3
	bne	a0, t0, fail
	# 22: the file removed
	li	s4, 22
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

# exec: execve(argv[0], {argv[0], "k"}, its own environment)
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

# again: the child: the file mapped, 'K' at 3000, kill(getpid(), SIGKILL)
again:	li	s4, 41
	li	a2, 2
	call	open
	mv	s2, a0
	li	a2, 3
	call	map
	li	t1, 3000
	add	t1, t1, a0
	li	t0, 'K'
	sb	t0, 0(t1)
	li	a7, 172
	ecall
	li	a1, 9
	li	a7, 129
	ecall
	j	fail

# open: openat(AT_FDCWD, name, a2, 0600)
open:	li	a0, -100
	la	a1, name
	li	a3, 0x180
	li	a7, 56
	ecall
	bltz	a0, fail
	ret

# cut: ftruncate(s2, a1)
cut:	mv	a0, s2
	li	a7, 46
	ecall
	bnez	a0, fail
	ret

# map: the file's 8192 bytes shared, a2 their protection
map:	li	a0, 0
	li	a1, 8192
	li	a3, 1
	mv	a4, s2
	li	a5, 0
	li	a7, 222
	ecall
	bltz	a0, fail
	ret

# byte: the file's byte at a3 (pread64)
byte:	mv	a0, s2
	la	a1, buf
	li	a2, 1
	li	a7, 67
	ecall
	li	t0, 1
	bne	a0, t0, fail
	la	t0, buf
	lbu	a0, 0(t0)
	ret

# bus: one more signal, SIGBUS with BUS_ADRERR at s6
bus:	la	t0, sig
	lw	t1, 0(t0)
	li	t2, 7
	bne	t1, t2, fail
	lw	t1, 4(t0)
	li	t2, 2
	bne	t1, t2, fail
	ld	t1, 8(t0)
	bne	t1, s6, fail
	sw	zero, 0(t0)
	ret

handler:
	la	t0, sig
	sw	a0, 0(t0)
	lw	t1, 8(a1)
	sw	t1, 4(t0)
	ld	t1, 16(a1)
	sd	t1, 8(t0)
	la	t0, next
	ld	t0, 0(t0)
	sd	t0, 176(a2)
	ret

	.data
name:	.asciz	"linux-host-map.tmp"
letter:	.asciz	"k"
b:	.byte	'B'
buf:	.byte	0
	.balign	8
act:	.dword	handler, 4, 0
next:	.dword	0
sig:	.word	0, 0
	.dword	0
args:	.dword	0, 0, 0
status:	.dword	0
