# CRS23 A5: text of no function's symbol with a switch and a call through a register: its places may be functions, so each stays one (§44.6)
# exit: 22
	.text
	.globl	_start
 _start:	li	s1, 0
	la	a1, sw
	ld	a1, 8(a1)
	jr	a1
.Lc0:	li	s1, 1
	j	.Lj
.Lc1:	li	s1, 2
.Lj:	la	a1, fns
	ld	a1, 8(a1)
	jalr	a1
	add	a0, a0, s1
	li	a7, 94
	ecall

.Lf0:	li	a0, 10
	ret
.Lf1:	li	a0, 20
	ret
	.data
	.p2align 3
sw:	.quad .Lc0, .Lc1
fns:	.quad .Lf0, .Lf1
