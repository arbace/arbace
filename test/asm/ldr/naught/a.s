# What two files say of x86-64's properties with no bit set: the one any file may have alone goes, the one all must have stays. Our own, for ldr-check (EPL-1.0).
	.globl naught_a
naught_a: nop
	.section .note.gnu.property,"a",@note
	.balign 8
	.long 4, 32, 5
	.asciz "GNU"
	.long 0xc0008005, 4, 0, 0
	.long 0xc0010003, 4, 0, 0
