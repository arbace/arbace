# Empty sections that a statement takes and another, behind it, says to keep. Our own, for gld-check (EPL-1.0).
	.globl _start
	.text
_start:	ret
	.section .void1,"aw"
	.balign 8
	.section .void2,"a"
	.balign 16
	.section .void3,"aw"
	.section .void4,"aw"
	.balign 32
	.data
	.byte 1
