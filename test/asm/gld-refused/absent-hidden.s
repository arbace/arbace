# calls a function that nobody has to define, and that is its own
	.text
	.weak	perhaps
	.hidden	perhaps
	.globl	calls
calls:	call	perhaps@PLT
	ret
