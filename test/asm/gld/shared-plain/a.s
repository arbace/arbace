# two symbols, no name of the object's own, no versions, no table of the frames
	.text
	.globl twice
	.type twice, @function
twice:
	.cfi_startproc
	leal (%rdi,%rdi), %eax
	ret
	.cfi_endproc
	.size twice, .-twice
	.globl own
	.hidden own
own:	jmp own
	.globl last
last:	ret
