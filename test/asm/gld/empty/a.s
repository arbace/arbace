# output sections with nothing in them: left out, or kept by an assignment to the counter; whose section their symbols then have
	.text
	.globl _start
_start:	ret
	.section .ro,"a",@progbits
	.byte 1,2,3
	.section .ro2,"a",@progbits
	.balign 16
	.byte 4
	.section .rw,"aw",@progbits
	.balign 8
	.quad 1
	.section .rw2,"aw",@progbits
	.quad 2
	.section .hollow,"aw",@progbits
	.balign 64
	.section .info,"a",@progbits
	.string "kept out of memory"
	.section .nob,"aw",@nobits
	.zero 100
