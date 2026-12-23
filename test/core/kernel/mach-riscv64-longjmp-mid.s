# riscv64 on the flat dialect (doc/core/SPEC.md §44.14), the twin of mach-amd64-longjmp-mid: a function between setjmp's and longjmp's, left and never come back
# to. It changes s0, which the buffer has (2 again after the landing, not its 5), and t3, which the buffer does not (its 7 stays, not the 1 of before).
# exit: 47
	.text
	.globl	_start
_start:	li	s0, 2
	li	t3, 1
	la	a0, buf
	call	setjmp
	la	t0, times
	lw	t1, 0(t0)
	addi	t1, t1, 1
	sw	t1, 0(t0)
	li	t2, 1
	bne	t1, t2, 2f
	call	mid
	unimp
2:	slli	a0, a0, 3
	add	a0, a0, t3
	slli	s0, s0, 4
	add	a0, a0, s0
	li	a7, 93
	ecall
	unimp

mid:	addi	sp, sp, -16
	sd	ra, 8(sp)
	sd	s0, 0(sp)
	li	s0, 5
	li	t3, 7
	la	a0, buf
	li	a1, 1
	call	longjmp
	ld	s0, 0(sp)
	ld	ra, 8(sp)
	addi	sp, sp, 16
	ret

setjmp:	sd	s0, 0(a0)
	sd	sp, 96(a0)
	sd	ra, 104(a0)
	li	a0, 0
	ret

longjmp:
	ld	s0, 0(a0)
	ld	sp, 96(a0)
	ld	ra, 104(a0)
	mv	a0, a1
	ret

	.bss
	.p2align 3
buf:	.zero	112
times:	.zero	4
