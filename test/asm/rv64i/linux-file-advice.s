# rv64i's program (emu-shared-atomics-1225): madvise and mremap of a file's mappings are the host's. A file of 12288 bytes, 'a' at 10, 'b' at 4106, 'c' at
# 8202, mapped shared (s) and private (v). MADV_DONTNEED of a private page written gives the file's byte back, the descriptor closed or not (3-5; zeros
# before); MADV_FREE of either is EINVAL (6, 7; 0 before); MADV_REMOVE of the private one EACCES (8), of the shared one a hole: 0 in the mapping and in
# the file, the next page kept (9-12; nothing done before); mremap of the shared one to its own size and to 5000 bytes keeps it in place, the third page
# gone (13-17; ENOMEM before). The exit status 0, or the number of the step that failed. Its control: EMU_INJECT=private, the shared one private.
# exit: 0
	.text
	.globl	_start
_start:
	li	s1, 1
	li	a0, -100
	la	a1, name
	li	a2, 578
	li	a3, 384
	li	a7, 56
	ecall
	bltz	a0, fail
	mv	s2, a0
	li	a0, 0
	add	a0, a0, s2
	li	a1, 12288
	li	a7, 46
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	a0, 0
	add	a0, a0, s2
	la	a1, abc
	li	a2, 1
	li	a3, 10
	li	a7, 68
	ecall
	li	t0, 1
	bne	a0, t0, fail
	li	a0, 0
	add	a0, a0, s2
	la	a1, abc1
	li	a2, 1
	li	a3, 4106
	li	a7, 68
	ecall
	li	t0, 1
	bne	a0, t0, fail
	li	a0, 0
	add	a0, a0, s2
	la	a1, abc2
	li	a2, 1
	li	a3, 8202
	li	a7, 68
	ecall
	li	t0, 1
	bne	a0, t0, fail
	li	s1, 2
	li	a0, 0
	li	a1, 12288
	li	a2, 3
	li	a3, 1
	li	a4, 0
	add	a4, a4, s2
	li	a5, 0
	li	a7, 222
	ecall
	bltz	a0, fail
	mv	s3, a0
	li	a0, 0
	li	a1, 12288
	li	a2, 3
	li	a3, 2
	li	a4, 0
	add	a4, a4, s2
	li	a5, 0
	li	a7, 222
	ecall
	bltz	a0, fail
	mv	s4, a0
	# 3-5: MADV_DONTNEED of the private one, its first two pages written
	li	s1, 3
	li	t1, 10
	add	t1, t1, s4
	li	t0, 120
	sb	t0, 0(t1)
	li	t1, 4106
	add	t1, t1, s4
	li	t0, 121
	sb	t0, 0(t1)
	li	a0, 0
	add	a0, a0, s4
	li	a1, 4096
	li	a2, 4
	li	a7, 233
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	t1, 10
	add	t1, t1, s4
	lbu	t0, 0(t1)
	li	t1, 97
	bne	t0, t1, fail
	li	s1, 4
	li	t1, 4106
	add	t1, t1, s4
	lbu	t0, 0(t1)
	li	t1, 121
	bne	t0, t1, fail
	li	t1, 4106
	add	t1, t1, s3
	lbu	t0, 0(t1)
	li	t1, 98
	bne	t0, t1, fail
	li	s1, 5
	li	a0, 0
	add	a0, a0, s2
	li	a7, 57
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	a0, 0
	add	a0, a0, s4
	li	a1, 12288
	li	a2, 4
	li	a7, 233
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	t1, 4106
	add	t1, t1, s4
	lbu	t0, 0(t1)
	li	t1, 98
	bne	t0, t1, fail
	li	a0, -100
	la	a1, name
	li	a2, 2
	li	a3, 0
	li	a7, 56
	ecall
	bltz	a0, fail
	mv	s2, a0
	# 6-8: MADV_FREE of both, MADV_REMOVE of the private one
	li	s1, 6
	li	a0, 0
	add	a0, a0, s3
	li	a1, 4096
	li	a2, 8
	li	a7, 233
	ecall
	li	t0, -22
	bne	a0, t0, fail
	li	s1, 7
	li	a0, 0
	add	a0, a0, s4
	li	a1, 4096
	li	a2, 8
	li	a7, 233
	ecall
	li	t0, -22
	bne	a0, t0, fail
	li	s1, 8
	li	a0, 0
	add	a0, a0, s4
	li	a1, 4096
	li	a2, 9
	li	a7, 233
	ecall
	li	t0, -13
	bne	a0, t0, fail
	# 9-12: MADV_REMOVE of the shared one's first page
	li	s1, 9
	li	a0, 0
	add	a0, a0, s3
	li	a1, 4096
	li	a2, 9
	li	a7, 233
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s1, 10
	li	t1, 10
	add	t1, t1, s3
	lbu	t0, 0(t1)
	li	t1, 0
	bne	t0, t1, fail
	li	s1, 11
	li	a0, 0
	add	a0, a0, s2
	la	a1, buf
	li	a2, 1
	li	a3, 10
	li	a7, 67
	ecall
	li	t0, 1
	bne	a0, t0, fail
	la	t0, buf
	lbu	t0, 0(t0)
	li	t1, 0
	bne	t0, t1, fail
	li	s1, 12
	li	a0, 0
	add	a0, a0, s2
	la	a1, buf
	li	a2, 1
	li	a3, 4106
	li	a7, 67
	ecall
	li	t0, 1
	bne	a0, t0, fail
	la	t0, buf
	lbu	t0, 0(t0)
	li	t1, 98
	bne	t0, t1, fail
	li	t1, 4106
	add	t1, t1, s3
	lbu	t0, 0(t1)
	li	t1, 98
	bne	t0, t1, fail
	# 13-17: mremap in place, the same size and a smaller one
	li	s1, 13
	li	a0, 0
	add	a0, a0, s3
	li	a1, 12288
	li	a2, 12288
	li	a3, 0
	li	a7, 216
	ecall
	bne	a0, s3, fail
	li	t1, 8202
	add	t1, t1, s3
	lbu	t0, 0(t1)
	li	t1, 99
	bne	t0, t1, fail
	li	s1, 14
	li	a0, 0
	add	a0, a0, s3
	li	a1, 12288
	li	a2, 5000
	li	a3, 0
	li	a7, 216
	ecall
	bne	a0, s3, fail
	li	s1, 15
	li	t1, 4107
	add	t1, t1, s3
	li	t0, 113
	sb	t0, 0(t1)
	li	a0, 0
	add	a0, a0, s2
	la	a1, buf
	li	a2, 1
	li	a3, 4107
	li	a7, 67
	ecall
	li	t0, 1
	bne	a0, t0, fail
	la	t0, buf
	lbu	t0, 0(t0)
	li	t1, 113
	bne	t0, t1, fail
	li	s1, 16
	li	a0, 0
	add	a0, a0, s2
	li	a1, 8192
	add	a1, a1, s3
	li	a2, 1
	li	a3, 0
	li	a7, 67
	ecall
	li	t0, -14
	bne	a0, t0, fail
	li	s1, 17
	li	a0, 0
	add	a0, a0, s3
	li	a1, 12288
	li	a2, 0
	li	a3, 0
	li	a7, 216
	ecall
	li	t0, -22
	bne	a0, t0, fail
	li	s1, 18
	li	a0, -100
	la	a1, name
	li	a2, 0
	li	a7, 35
	ecall
	li	t0, 0
	bne	a0, t0, fail
	li	s1, 0
fail:	mv	a0, s1
	li	a7, 94
	ecall

	.data
name:	.asciz	"linux-file-advice.tmp"
abc:	.byte	97
abc1:	.byte	98
abc2:	.byte	99
buf:	.byte	0
