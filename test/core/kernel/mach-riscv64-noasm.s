# crs23-signals-1223 (doc/core/SPEC.md §44.10): a program its assembler refuses, an instruction riscv64 has none of. The judge names it with
# the class build-tests gives it, one failure among the others, never the end of `check ... all`
# exit: 0
	.text
	.globl	_start
_start:	frobnicate	a0, a1
	li	a7, 93
	ecall
