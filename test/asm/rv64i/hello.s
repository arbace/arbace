# rv64i's first program (RV7): hello, world by write(2), then exit_group(2) with 0; assembled and linked by Arbace's riscv64
# assembler and linker, run on rv64i from its bytes (AOT) and from its forms (eval)
# exit: 0
# stdout: "hello, world\n"
	.text
	.globl	_start
_start:
	li	a0, 1
	la	a1, msg
	li	a2, 13
	li	a7, 64
	ecall
	li	a0, 0
	li	a7, 94
	ecall

	.section .rodata
msg:	.ascii	"hello, world\n"
