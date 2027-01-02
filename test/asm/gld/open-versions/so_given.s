# a library whose names have versions, one of which it keeps to itself
	.text
	.irp n, given, given_new, given_plain, given_old
	.globl \n
	.type \n,@function
\n:	ret
	.size \n,.-\n
	.endr
	.data
	.globl given_word
	.type given_word,@object
given_word: .long 4
	.size given_word,4
