# How far from its address a section is loaded behind one the script loads elsewhere, when sections with nothing in them stand between, before or behind it. Our own, for gld-check (EPL-1.0).
	.globl _start
	.text
_start:	ret
	.section .far,"a"
	.byte 1, 2
	.section .void,"aw"
	.balign 32
	.section .none,"a"
	.section .less,"aw"
	.byte 3
	.section .more,"aw"
	.byte 4, 5, 6
	.section .told,"a"
	.byte 7
