# rv64i's program (RV7): a fault: the process ends by the signal's default action (status 128 + the signal)
# exit: 139
# stdout: ""
	.text
	.globl	_start
_start:
	lla	a0, ro
	sd	a0, 0(a0)
	li	a0, 0
	li	a7, 94
	ecall

	.data
	.p2align	3
cell:	.dword	0, 0
	.section .rodata
ro:	.dword	0
