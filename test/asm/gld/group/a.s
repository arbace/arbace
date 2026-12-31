# libraries between --start-group and --end-group are searched in turn until none gives a member any more
	.globl _start
	.text
_start:	call f
	call k
