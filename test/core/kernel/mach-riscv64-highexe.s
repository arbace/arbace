# asm-statics-1225 (doc/core/SPEC.md §46.10): an executable linked wholly above the evaluator's own data (from 0x8000000, a few MiB),
# its text at 0x10000000 and its data at 0x10100000, as -Ttext-segment or a RISC-V board's 0x80000000 put one: it runs, no segment
# meets that data
# section-start: .text=0x10000000 .data=0x10100000
# exit: 5
# stdout: "hi\n"
	.text
	.globl	_start
_start:
	li	a0, 1
	lla	a1, msg
	li	a2, 3
	li	a7, 64
	ecall
	lla	t0, word
	ld	a0, 0(t0)
	li	a7, 93
	ecall
	.data
msg:	.ascii	"hi\n"
	.p2align 3
word:	.quad	5
