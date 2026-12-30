# placement: the first statement that names a section has it; several patterns of one statement keep the files' order, two statements don't
	.section .text.b,"ax",@progbits
	.globl _start
_start:	call f1
	ret
	.section .text.a,"ax",@progbits
f_a:	.byte 1,2,3
	.section .d.late,"aw",@progbits
	.balign 4
	.long 0x11111111
	.section .d.early,"aw",@progbits
	.balign 16
	.long 0x22222222
	.section .d.x9,"aw",@progbits
	.byte 9
	.section .d.xq,"aw",@progbits
	.byte 10
	.section .drop.one,"aw",@progbits
	.byte 0xff
	.section .tab.200,"a",@progbits
	.byte 0x20
	.section .tab.100,"a",@progbits
	.byte 0x10
	.section .al.1,"a",@progbits
	.balign 2
	.byte 1
	.section .al.2,"a",@progbits
	.balign 32
	.byte 2
	.section .only,"a",@progbits
	.byte 0xaa
