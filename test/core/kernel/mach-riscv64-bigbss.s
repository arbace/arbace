# riscv-gcc-1225 (doc/core/SPEC.md §46.10): a writable segment with bytes in the file and 48 MiB of .bss after them (mini.c's arena, at
# 0x1b000 under gcc): mapped, it reaches over 0x1000000, where crt kept its read-only data, and the segments' bytes were copied from
# there after it, zeros; the string in .rodata and the word in .data are read whole
# exit: 5
# stdout: "hi\n"
	.text
	.globl	_start
_start:
	li	a0, 1
	lui	a1, %hi(msg)
	addi	a1, a1, %lo(msg)
	li	a2, 3
	li	a7, 64
	ecall
	lui	t0, %hi(word)
	ld	a0, %lo(word)(t0)
	lui	t0, %hi(arena)
	addi	t0, t0, %lo(arena)
	li	t1, 0x2fff000
	add	t0, t0, t1
	sd	a0, 0(t0)
	ld	a0, 0(t0)
	li	a7, 93
	ecall
	.section .rodata
msg:	.ascii	"hi\n"
	.data
word:	.quad	5
	.bss
arena:	.zero	50331648
