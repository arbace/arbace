# CRS23 A5: jumps through tables, as compilers write a switch (doc/core/SPEC.md §44.6): differences of 32 bits from the table's start, and
# addresses of 32 bits; a case that falls into the next, one that goes back to the jump.
# exit: 62
	.text
	.globl	_start
_start:
	li	s0, 0
	li	s1, 0
1:	mv	a0, s0
	call	near
	add	s1, s1, a0
	mv	a0, s0
	call	far
	add	s1, s1, a0
	addi	s0, s0, 1
	li	t0, 6
	bne	s0, t0, 1b
	mv	a0, s1
	li	a7, 94
	ecall
	.globl	near
	.type	near, @function
near:	li	a5, 3
	bgtu	a0, a5, .Lnone
	la	a4, .Ltable
	slli	a0, a0, 2
	add	a0, a0, a4
	lw	a0, 0(a0)
	add	a0, a0, a4
	li	a3, 1
	jr	a0
.Lzero:	li	a0, 7
	ret
.Lone:	addi	a3, a3, 4
.Ltwo:	addi	a3, a3, 8
	mv	a0, a3
	ret
.Lnone:	li	a0, 2
	ret
	.size	near, . - near
	.globl	far
	.type	far, @function
far:	li	a4, 0
.Lagain:	li	a5, 3
	bgtu	a0, a5, .Lout
	slli	a5, a0, 2
	la	a3, .Laddresses
	add	a5, a5, a3
	lwu	a5, 0(a5)
	jr	a5
.Lfirst:	li	a0, 5
	add	a0, a0, a4
	ret
.Lback:	addi	a0, a0, -1
	addi	a4, a4, 3
	j	.Lagain
.Lout:	li	a0, 1
	ret
	.size	far, . - far
	.section .rodata
	.p2align 2
.Ltable:	.word	.Lzero - .Ltable, .Lone - .Ltable, .Ltwo - .Ltable, .Lnone - .Ltable
.Laddresses:	.word	.Lfirst, .Lback, .Lback, .Lout
