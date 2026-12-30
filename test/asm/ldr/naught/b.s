# The second of the two. Our own, for ldr-check (EPL-1.0).
	.globl naught_b
naught_b: nop
	.section .note.gnu.property,"a",@note
	.balign 8
	.long 4, 32, 5
	.asciz "GNU"
	.long 0xc0008005, 4, 0, 0
	.long 0xc0010003, 4, 0, 0
