# CRS23 A5: new memory put where the text is: the kernel takes the code away and rv64i ends with 139; the core's code would stay,
# so it traps by name
# exit: 139
	.text
	.globl	_start
_start:	la	a0, _start
	li	t0, -4096
	and	a0, a0, t0
	li	a1, 4096
	li	a2, 3
	li	a3, 0x32		# MAP_PRIVATE, MAP_FIXED, MAP_ANONYMOUS
	li	a4, -1
	li	a5, 0
	li	a7, 222
	ecall
	li	a0, 3
	li	a7, 94
	ecall
