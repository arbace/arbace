	.text
	.globl w
	.type w,@function
w:	ret
	.size w, .-w
	.weak w2
w2:	.byte 5
inner:	.byte 6
	.globl h1
	.type h1,@object
	.size h1, 1
h1:	.byte 7
	.globl later
	.protected later
later:	.byte 8
	.data
	.quad inner - ., later
	.long inner - .
	.byte 1
