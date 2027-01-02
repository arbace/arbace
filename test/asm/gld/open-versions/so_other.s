# another one
	.text
	.irp n, another, another_new, yet_another
	.globl \n
	.type \n,@function
\n:	ret
	.size \n,.-\n
	.endr
