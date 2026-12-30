# Sections with nothing in them, between and beside others: which address each has, what it moves, and which section the names in it belong to. Our own, for gld-check (EPL-1.0).
	.globl _start, in_bare, in_wide, in_far, in_info
	.text
_start:	ret
	.section .bare,"a"
in_bare:
	.section .wide,"aw"
	.balign 32
in_wide:
	.section .far,"ax"
in_far:
	.section .info,"a"
in_info:
	.section .ro,"a"
	.byte 1, 2, 3
	.section .rw,"aw"
	.byte 4, 5
	.section .late,"aw"
	.byte 6
	.section .zeros,"aw",@nobits
	.skip 7
