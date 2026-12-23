# riscv64 on the flat dialect (doc/core/SPEC.md §44.6), the twin of mach-amd64-switch-cold: a switch with cases in the function's cold part, that part's first address one.
# exit: 42
	.text
	.globl	_start
	.type	_start, @function
_start:	li	s0, 0
	li	s1, 0
1:	mv	a0, s0
	call	another
	add	s1, s1, a0
	addi	s0, s0, 1
	li	t0, 3
	bne	s0, t0, 1b
	mv	a0, s1
	li	a7, 93
	ecall
	.size	_start, .-_start
	.globl	another
	.type	another, @function
	.globl	picked
	.type	picked, @function
another:
picked:	li	s2, 10
	la	a4, .Ltable
	slli	a5, a0, 2
	add	a5, a5, a4
	lw	a5, 0(a5)
	add	a5, a5, a4
	jr	a5
.La:	addi	s2, s2, 1
.Lend:	mv	a0, s2
	ret
	.size	picked, .-picked
	.section .text.unlikely,"ax",@progbits
	.type	picked.cold, @function
picked.cold:
.Lb:	addi	s2, s2, 2
	j	.Lend
.Lc:	addi	s2, s2, 9
	j	.Lend
	.size	picked.cold, .-picked.cold
	.section .rodata
	.p2align 2
.Ltable:	.word	.La - .Ltable, .Lb - .Ltable, .Lc - .Ltable
