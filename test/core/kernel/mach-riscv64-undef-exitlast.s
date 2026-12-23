# riscv64 on the flat dialect (undef-any-1223, doc/core/SPEC.md §46.8): exit as its function's last instruction, and another function,
# fallen_into, after it in the text, which nothing calls. exit does not come back (run.ae's `ends`, riscv64's 93 as arm64's): nothing falls
# into fallen_into, so it is not lowered (the row's :lacks), and a trap by name stands after the call should it come back. No cell is ever
# undefined on riscv64, so what a fall-through would cost shows in the text alone.
# exit: 3
	.text
	.globl	_start
	.type	_start,@function
_start:
	li	a0, 3
	li	a7, 93
	ecall
	.globl	fallen_into
	.type	fallen_into,@function
fallen_into:
	li	a0, 9
	li	a7, 93
	ecall
