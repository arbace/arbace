# the values of expressions: numbers, absolute addresses and addresses in a section
	.text
	.globl _start
_start:	nop
	.quad n1, n2, n3, n4, n5, n6, s1, s2, s3, s4, s5, s6
	.quad t1, t2, t3, t4, want, own, lma, alias, late, m1, m2, m3, w1
	.data
	.globl obj
	.type obj,@object
	.size obj, 8
obj:	.quad 1
	.globl own
own:	.quad 2
	.globl weakone
	.weak weakone
weakone: .quad 3
	.bss
	.zero 24
