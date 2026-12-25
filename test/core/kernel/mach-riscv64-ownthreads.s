# asm-statics-2-1225 (doc/core/SPEC.md §46.10): a program that may make a thread, whose state is thread-local in the evaluator and takes its place
# among the static data all the same. The state and the segments' bytes need a second slab from 0x8101000, and a segment of the program's
# own is there: refused by name. Without the state counted they would seem to fit the first, and the segment was mapped over the second.
# section-start: .text=0x10000 .data=0x20000 .far=0x8110000
# exit: 7
	.text
	.globl	_start
_start:
	lla	t0, last
	ld	a0, 0(t0)
	bnez	a0, 1f
	li	a7, 220
	ecall
1:	li	a7, 93
	ecall
	.data
	.zero	1034000
	.p2align 3
last:	.quad	7
	.bss
	.zero	8
	.section .far,"a",@progbits
	.zero	2800
