# riscv64 on the flat dialect (doc/core/SPEC.md §44.14), the twin of mach-amd64-longjmp-kept: what longjmp's landing alone reads: the value longjmp gives (1), and a
# register written before the call of longjmp that neither function touches (7).
# exit: 15
	.text
	.globl	_start
_start:	la	a0, buf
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
2:	slli	a0, a0, 3
	add	a0, a0, t3
	li	a7, 93
	ecall
	unimp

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
