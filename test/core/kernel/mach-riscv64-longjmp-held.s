# riscv64 on the flat dialect (doc/core/SPEC.md §44.14): a register given to a callee before setjmp's call and changed after it: at the landing the state has the old
# value (1), not this function's own (7), and it is given again to the next callee that reads it (§44.6's cut).
# exit: 7
	.text
	.globl	_start
_start:	li	t3, 1
	call	get
	la	a0, buf
	call	setjmp
	la	t0, times
	lw	t1, 0(t0)
	addi	t1, t1, 1
	sw	t1, 0(t0)
	li	t2, 1
	bne	t1, t2, 2f
	li	t3, 7
	la	a0, buf
	li	a1, 1
	call	longjmp
	unimp
2:	call	get
	li	a7, 93
	ecall
	unimp

get:	mv	a0, t3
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
