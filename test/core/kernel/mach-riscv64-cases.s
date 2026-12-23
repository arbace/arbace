# CRS23 A5: two switches by tables of addresses of 64 bits whose cases share what follows, one in a function, one in text of no function's
# symbol: a case is no function of its own, so what they share is there once (doc/core/SPEC.md §44.6; :lines in mach-flat-riscv64.edn)
# exit: 35
	.text
	.globl	_start
_start:	li	s0, 0
	li	s1, 0
1:	mv	a0, s0
	call	typed
	add	s1, s1, a0
	la	a1, plain
	slli	a0, s0, 3
	add	a1, a1, a0
	ld	a1, 0(a1)
	jr	a1
.Lp0:	addi	s1, s1, 0
	j	.Lboth
.Lp1:	addi	s1, s1, 1
	j	.Lboth
.Lp2:	addi	s1, s1, 2
	j	.Lboth
.Lp3:	addi	s1, s1, 0
	j	.Lboth
.Lp4:	addi	s1, s1, 1
	j	.Lboth
.Lp5:	addi	s1, s1, 2
	j	.Lboth
.Lp6:	addi	s1, s1, 0
	j	.Lboth
.Lp7:	addi	s1, s1, 1
	j	.Lboth
.Lboth:
	.rept	30
	addi	s2, s2, 1
	xor	s3, s3, s2
	.endr
	addi	s0, s0, 1
	li	a0, 8
	bne	s0, a0, 1b
	mv	a0, s1
	li	a7, 94
	ecall
	.globl	typed
	.type	typed, @function
typed:	la	a1, cases
	slli	a0, a0, 3
	add	a1, a1, a0
	ld	a1, 0(a1)
	li	a0, 0
	jr	a1
.Lc0:	addi	a0, a0, 0
	j	.Ltail
.Lc1:	addi	a0, a0, 1
	j	.Ltail
.Lc2:	addi	a0, a0, 2
	j	.Ltail
.Lc3:	addi	a0, a0, 3
	j	.Ltail
.Lc4:	addi	a0, a0, 4
	j	.Ltail
.Lc5:	addi	a0, a0, 5
	j	.Ltail
.Lc6:	addi	a0, a0, 6
	j	.Ltail
.Lc7:	addi	a0, a0, 7
	j	.Ltail
.Ltail:
	.rept	30
	addi	a2, a2, 1
	xor	a3, a3, a2
	.endr
	ret
	.size	typed, . - typed
	.section .rodata
	.p2align 3
plain:	.quad .Lp0, .Lp1, .Lp2, .Lp3, .Lp4, .Lp5, .Lp6, .Lp7
cases:	.quad .Lc0, .Lc1, .Lc2, .Lc3, .Lc4, .Lc5, .Lc6, .Lc7
