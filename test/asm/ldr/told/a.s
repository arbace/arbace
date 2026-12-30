# What several objects say of one name's type and size. Our own, for ldr-check (EPL-1.0).
	.globl _start
	.text
_start:	ret
	.data
	.type weak_first,@object
	.size weak_first,8
	.weak weak_first
weak_first: .quad 1
	.type weak_told,@object
	.size weak_told,8
	.weak weak_told
weak_told: .quad 1
	.type asked_first,@function
	.size asked_first,12
	.quad asked_first
	.globl strong_first
strong_first: .quad 2
	.globl plain_first
plain_first: .quad 3
