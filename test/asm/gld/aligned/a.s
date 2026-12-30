# Which alignment counts where: the script's beside the inputs', for an address said, for the address a section is loaded at; and what is defined where a script asks. Our own, for gld-check (EPL-1.0).
	.globl _start, object_s
	.text
_start:	ret
	.section .one,"a"
	.balign 4
	.long 1
	.section .two,"aw"
	.balign 16
object_s:
	.quad 2, 3
	.section .three,"aw"
	.byte 4
	.section .four,"aw"
	.balign 8
	.quad 5
	.weak nobody_s
	.quad nobody_s
