# .text ends without a transfer; the next section's code starts after 6 bytes that are no code: rv64i stops at the zeros between
# (doc/core/SPEC.md §44.6)
# exit: 132
	.text
	.globl _start
_start:	la	t1, n
	c.li	a1, 3
	c.li	a0, 3
	.section .zz,"ax",@progbits
	.p2align 4
	li	a0, 9
	li	a7, 94
	ecall
	.data
n:	.quad 0
