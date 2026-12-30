# symbols of sections left out, between neighbours of every kind; hidden symbols of the script; a hollow section between two others
	.text
	.globl _start
_start:	ret
	.section .data.a,"aw",@progbits
	.byte 1
	.section .bss.a,"aw",@nobits
	.zero 9
	.section .ro.b,"a",@progbits
	.byte 2
	.section .hollow,"aw",@progbits
	.balign 64
	.section .x.c,"ax",@progbits
	.byte 3
	.section .out,"",@progbits
	.byte 4
	.section .rw.d,"aw",@progbits
	.byte 5
	.section .rwx.e,"awx",@progbits
	.byte 6
