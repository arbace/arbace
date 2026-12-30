// gas: --gdwarf-4
// The line table counts instructions; data has no line, .inst has one. What the assembler makes itself comes in an order of its own. Arbace's own, EPL-1.0.
	nop
	nop
	.inst 0xd503201f
	.word 5

	nop
	.rept 90
	nop
	.endr
	.byte 1
	nop
	.subsection 1
	nop
	.byte 1
	.section .more,"ax",@progbits
	ldr x0, =5
	nop
