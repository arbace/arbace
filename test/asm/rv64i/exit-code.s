# rv64i's program (RV7): exit_group(2)'s status, by exit(2) of the only thread
# exit: 42
# stdout: ""
	.text
	.globl	_start
_start:
	li	a0, 42
	li	a7, 93
	ecall
	li	a0, 1
	li	a7, 93
	ecall
