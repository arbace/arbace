# Our own, for gld-check (EPL-1.0).
	.data
	.globl weak_first, weak_told, asked_first
weak_first: .quad 4
	.type weak_told,@function
	.size weak_told,3
weak_told: .quad 4
asked_first: .quad 5
	.type strong_first,@object
	.size strong_first,8
	.weak strong_first
strong_first: .quad 6
	.type plain_first,@function
	.quad plain_first
