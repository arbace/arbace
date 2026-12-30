# Whether an empty section at the end of a loaded segment belongs to it, by default program headers. Our own, for gld-check (EPL-1.0).
	.globl _start
	.text
_start:	ret
	.section .void,"aw"
	.balign 32
	.data
	.byte 1, 2, 3
