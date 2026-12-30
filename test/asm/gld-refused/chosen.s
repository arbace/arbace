# a local function that is chosen at the start, called
	.text
	.type	pick, @gnu_indirect_function
pick:	ret
	.globl _start
_start:	call pick
	.data
	.long 1
