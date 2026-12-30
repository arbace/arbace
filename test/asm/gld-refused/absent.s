# calls a function that nobody has to define, and that another object may
	.text
	.weak	perhaps
	.globl	calls
calls:	call	perhaps@PLT
	ret
