# An i386 shared object that asks for nothing of where it is. Our own, for gld-check.
	.text
	.globl twice
	.type twice, @function
twice:	.cfi_startproc
	addl %eax, %eax
	ret
	.cfi_endproc
	.size twice, .-twice
	.globl last
last:	ret
	.data
	.long 3
