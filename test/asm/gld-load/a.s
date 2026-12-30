# our own: what a kernel that may be loaded elsewhere, with a table of places out of order, says of itself (arbace.asm.linux)
	.text
	.globl _start
_start:	movq $spot, %rax
	call near
	movq $_start+4, %rcx
near:	ret
	.globl apart
apart = 0x1234
	.data
spot:	.quad near
	.long near - .
	.quad _start
	.section .orc_unwind_ip,"a"
	.long near - .
	.long _start - .
	.long near - .
	.section .orc_unwind,"a"
	.byte 1, 1, 1, 1, 1, 1
	.byte 2, 2, 2, 2, 2, 2
	.byte 3, 3, 3, 3, 3, 3
	.section .plain,"",@progbits
	.globl told
told:	.long 0
	.section .odd,"w",@progbits
odd:	.quad near
	.section .debug_ours,"",@progbits
seen:	.quad near
